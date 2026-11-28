/*
 * Fish-IRCd Windows compatibility layer: Windows service support.
 *
 * Provides the Service Control Manager (SCM) integration used by "ircd -S",
 * the service installation helpers behind "ircd --install-service" and the
 * Event Log output used by the syslog() emulation while running as a service.
 * See win32_compat.h for an overview.
 */
#ifdef _WIN32

#include "win32_compat.h"

#include <winsvc.h>
#include <stdarg.h>
#include <stdio.h>

#define SERVICE_WAIT_MS   30000
#define SERVICE_STOP_POLL 250
#define DELETE_ACCESS     0x00010000L
#define EVENTLOG_KEY      "SYSTEM\\CurrentControlSet\\Services\\EventLog\\Application\\"
/* EventCreate.exe provides event IDs 1-1000 whose text is just "%1", so the
 * Event Viewer shows the message without a message DLL of our own. */
#define EVENTLOG_MESSAGE_ID 1

static char service_name[256];
static SERVICE_STATUS_HANDLE status_handle;
static SERVICE_STATUS status;
static CRITICAL_SECTION status_lock;
static HANDLE connected_event;
static HANDLE exit_event;
static HANDLE stopped_event;
static HANDLE eventlog_handle;
static volatile LONG service_mode;
static volatile LONG service_running;
static volatile LONG stop_requested;
static volatile LONG dispatcher_error;

static int valid_service_name(const char *name)
{
  return name && name[0] && strlen(name) < sizeof(service_name);
}

static void report_status(DWORD state, DWORD win32_exit, DWORD specific,
                          DWORD wait_hint)
{
  static DWORD checkpoint;

  EnterCriticalSection(&status_lock);
  status.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
  status.dwCurrentState = state;
  status.dwControlsAccepted = state == SERVICE_RUNNING
    ? SERVICE_ACCEPT_STOP | SERVICE_ACCEPT_SHUTDOWN | SERVICE_ACCEPT_PARAMCHANGE
    : 0;
  status.dwWin32ExitCode = win32_exit;
  status.dwServiceSpecificExitCode = specific;
  status.dwCheckPoint = (state == SERVICE_RUNNING || state == SERVICE_STOPPED)
    ? 0 : ++checkpoint;
  status.dwWaitHint = wait_hint;
  if (status_handle)
    SetServiceStatus(status_handle, &status);
  LeaveCriticalSection(&status_lock);
}

static DWORD WINAPI service_ctrl(DWORD control, DWORD type, LPVOID data,
                                 LPVOID context)
{
  (void)type;
  (void)data;
  (void)context;

  switch (control) {
  case SERVICE_CONTROL_STOP:
  case SERVICE_CONTROL_SHUTDOWN:
    InterlockedExchange(&stop_requested, 1);
    report_status(SERVICE_STOP_PENDING, NO_ERROR, 0, SERVICE_WAIT_MS);
    /* A stop can arrive while the server is still starting, before it has
     * registered its signal handler. win_service_running() delivers it then. */
    win_raise_signal(SIGTERM);
    return NO_ERROR;
  case SERVICE_CONTROL_PARAMCHANGE:
    /* "sc control <name> paramchange" rehashes the configuration. */
    win_raise_signal(SIGHUP);
    return NO_ERROR;
  case SERVICE_CONTROL_INTERROGATE:
    return NO_ERROR;
  default:
    return ERROR_CALL_NOT_IMPLEMENTED;
  }
}

static void WINAPI service_main(DWORD argc, LPSTR *argv)
{
  (void)argc;
  (void)argv;

  status_handle = RegisterServiceCtrlHandlerExA(service_name, service_ctrl, NULL);
  if (!status_handle) {
    InterlockedExchange(&dispatcher_error, (LONG)GetLastError());
    SetEvent(connected_event);
    return;
  }
  report_status(SERVICE_START_PENDING, NO_ERROR, 0, SERVICE_WAIT_MS);
  SetEvent(connected_event);

  /* Keep this thread until the server leaves exit(). */
  WaitForSingleObject(exit_event, INFINITE);
  if (stop_requested || service_running)
    report_status(SERVICE_STOPPED, NO_ERROR, 0, 0);
  else
    report_status(SERVICE_STOPPED, ERROR_SERVICE_SPECIFIC_ERROR, 1, 0);
  SetEvent(stopped_event);
}

static DWORD WINAPI dispatcher_thread(LPVOID arg)
{
  SERVICE_TABLE_ENTRYA table[2];

  (void)arg;
  table[0].lpServiceName = service_name;
  table[0].lpServiceProc = service_main;
  table[1].lpServiceName = NULL;
  table[1].lpServiceProc = NULL;
  if (!StartServiceCtrlDispatcherA(table)) {
    InterlockedExchange(&dispatcher_error, (LONG)GetLastError());
    SetEvent(connected_event);
  }
  return 0;
}

static void service_atexit(void)
{
  if (!service_mode)
    return;
  SetEvent(exit_event);
  WaitForSingleObject(stopped_event, 10000);
}

unsigned long win_service_connect(const char *name)
{
  HANDLE thread;
  DWORD wait;

  if (!valid_service_name(name))
    return ERROR_INVALID_NAME;
  strncpy(service_name, name, sizeof(service_name) - 1);
  service_name[sizeof(service_name) - 1] = '\0';
  InitializeCriticalSection(&status_lock);
  connected_event = CreateEventA(NULL, TRUE, FALSE, NULL);
  exit_event = CreateEventA(NULL, TRUE, FALSE, NULL);
  stopped_event = CreateEventA(NULL, TRUE, FALSE, NULL);
  if (!connected_event || !exit_event || !stopped_event)
    return GetLastError();
  thread = CreateThread(NULL, 0, dispatcher_thread, NULL, 0, NULL);
  if (!thread)
    return GetLastError();
  CloseHandle(thread);

  wait = WaitForSingleObject(connected_event, SERVICE_WAIT_MS);
  if (wait != WAIT_OBJECT_0)
    return wait == WAIT_TIMEOUT ? ERROR_TIMEOUT : GetLastError();
  if (dispatcher_error)
    return (unsigned long)dispatcher_error;
  InterlockedExchange(&service_mode, 1);
  atexit(service_atexit);
  return 0;
}

void win_service_running(void)
{
  if (!service_mode)
    return;

  InterlockedExchange(&service_running, 1);
  if (!stop_requested)
    report_status(SERVICE_RUNNING, NO_ERROR, 0, 0);

  /* Recheck after reporting: STOP may have raced with the state transition. */
  if (stop_requested) {
    report_status(SERVICE_STOP_PENDING, NO_ERROR, 0, SERVICE_WAIT_MS);
    win_raise_signal(SIGTERM);
    return;
  }
}

int win_service_active(void)
{
  return service_mode != 0;
}

/* ---- Event Log -------------------------------------------------------- */

int win_eventlog_write(int priority, const char *message)
{
  WORD type;
  const char *strings[1];

  if (!service_mode)
    return 0;
  if (!eventlog_handle) {
    eventlog_handle = RegisterEventSourceA(NULL, service_name);
    if (!eventlog_handle)
      return 0;
  }
  switch (priority & 7) {
  case LOG_EMERG:
  case LOG_ALERT:
  case LOG_CRIT:
  case LOG_ERR:     type = EVENTLOG_ERROR_TYPE; break;
  case LOG_WARNING: type = EVENTLOG_WARNING_TYPE; break;
  default:          type = EVENTLOG_INFORMATION_TYPE; break;
  }
  strings[0] = message;
  return ReportEventA(eventlog_handle, type, 0, EVENTLOG_MESSAGE_ID, NULL, 1, 0,
                      strings, NULL) != 0;
}

/* ---- error text -------------------------------------------------------- */

const char *win_error_message(unsigned long error)
{
  static char buffer[512];
  DWORD length = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM |
                                FORMAT_MESSAGE_IGNORE_INSERTS, NULL,
                                (DWORD)error, 0, buffer, sizeof(buffer), NULL);

  while (length && (buffer[length - 1] == '\r' || buffer[length - 1] == '\n' ||
                    buffer[length - 1] == ' '))
    buffer[--length] = '\0';
  if (!length)
    snprintf(buffer, sizeof(buffer), "Windows error %lu", error);
  return buffer;
}

/* ---- installation ------------------------------------------------------ */

static DWORD register_event_source(const char *name)
{
  char key_name[512];
  HKEY key;
  LONG result;
  DWORD types = EVENTLOG_ERROR_TYPE | EVENTLOG_WARNING_TYPE |
                EVENTLOG_INFORMATION_TYPE;
  static const char message_file[] = "%SystemRoot%\\System32\\EventCreate.exe";

  snprintf(key_name, sizeof(key_name), EVENTLOG_KEY "%s", name);
  result = RegCreateKeyExA(HKEY_LOCAL_MACHINE, key_name, 0, NULL, 0,
                           KEY_SET_VALUE, NULL, &key, NULL);
  if (result != ERROR_SUCCESS)
    return (DWORD)result;
  result = RegSetValueExA(key, "EventMessageFile", 0, REG_EXPAND_SZ,
                          (const BYTE *)message_file, sizeof(message_file));
  if (result == ERROR_SUCCESS)
    result = RegSetValueExA(key, "TypesSupported", 0, REG_DWORD,
                            (const BYTE *)&types, sizeof(types));
  RegCloseKey(key);
  if (result != ERROR_SUCCESS)
    RegDeleteKeyA(HKEY_LOCAL_MACHINE, key_name);
  return (DWORD)result;
}

static DWORD configure_service(SC_HANDLE service)
{
  static char description[] =
    "Fish-IRCd IRC server. \"sc control <name> paramchange\" reloads the "
    "configuration.";
  SERVICE_DESCRIPTIONA desc;
  SERVICE_DELAYED_AUTO_START_INFO delayed;
  SC_ACTION actions[3];
  SERVICE_FAILURE_ACTIONSA failure;

  desc.lpDescription = description;
  if (!ChangeServiceConfig2A(service, SERVICE_CONFIG_DESCRIPTION, &desc))
    return GetLastError();

  /* Start after the network is up. */
  delayed.fDelayedAutostart = TRUE;
  if (!ChangeServiceConfig2A(service, SERVICE_CONFIG_DELAYED_AUTO_START_INFO,
                             &delayed))
    return GetLastError();

  /* Restart after a crash, but give up when it keeps crashing. */
  actions[0].Type = SC_ACTION_RESTART;
  actions[0].Delay = 5000;
  actions[1].Type = SC_ACTION_RESTART;
  actions[1].Delay = 15000;
  actions[2].Type = SC_ACTION_NONE;
  actions[2].Delay = 0;
  memset(&failure, 0, sizeof(failure));
  failure.dwResetPeriod = 86400;
  failure.cActions = 3;
  failure.lpsaActions = actions;
  if (!ChangeServiceConfig2A(service, SERVICE_CONFIG_FAILURE_ACTIONS, &failure))
    return GetLastError();
  return ERROR_SUCCESS;
}

unsigned long win_service_install(const char *name, const char *exe,
                                  char *const args[])
{
  SC_HANDLE manager, service;
  char **argv;
  char *command_line;
  int count = 0, i;
  DWORD error;

  if (!valid_service_name(name))
    return ERROR_INVALID_NAME;
  while (args && args[count])
    count++;
  argv = (char **)malloc((count + 4) * sizeof(*argv));
  if (!argv)
    return ERROR_NOT_ENOUGH_MEMORY;
  argv[0] = (char *)exe;
  argv[1] = "-S";
  argv[2] = (char *)name;
  for (i = 0; i < count; i++)
    argv[i + 3] = args[i];
  argv[count + 3] = NULL;
  command_line = win_build_command_line(argv);
  free(argv);
  if (!command_line)
    return ERROR_NOT_ENOUGH_MEMORY;

  manager = OpenSCManagerA(NULL, NULL, SC_MANAGER_CREATE_SERVICE);
  if (!manager) {
    error = GetLastError();
    free(command_line);
    return error;
  }
  service = CreateServiceA(manager, name, "Fish-IRCd", SERVICE_ALL_ACCESS,
                           SERVICE_WIN32_OWN_PROCESS, SERVICE_AUTO_START,
                           SERVICE_ERROR_NORMAL, command_line, NULL, NULL,
                           NULL, NULL, NULL);
  error = service ? ERROR_SUCCESS : GetLastError();
  free(command_line);
  if (service) {
    error = configure_service(service);
    if (error == ERROR_SUCCESS)
      error = register_event_source(name);
    if (error != ERROR_SUCCESS)
      DeleteService(service);
    CloseServiceHandle(service);
  }
  CloseServiceHandle(manager);
  return error;
}

/* Wait until the service has stopped (or is gone); 0 on success. */
static DWORD wait_for_stop(SC_HANDLE service, DWORD timeout)
{
  SERVICE_STATUS st;
  DWORD waited = 0;

  for (;;) {
    if (!QueryServiceStatus(service, &st))
      return GetLastError();
    if (st.dwCurrentState == SERVICE_STOPPED)
      return ERROR_SUCCESS;
    if (waited >= timeout)
      return ERROR_SERVICE_REQUEST_TIMEOUT;
    Sleep(SERVICE_STOP_POLL);
    waited += SERVICE_STOP_POLL;
  }
}

static DWORD stop_service(SC_HANDLE service, DWORD timeout)
{
  SERVICE_STATUS st;
  DWORD waited = 0;

  for (;;) {
    if (!QueryServiceStatus(service, &st))
      return GetLastError();
    if (st.dwCurrentState == SERVICE_STOPPED)
      return ERROR_SUCCESS;
    if (st.dwCurrentState != SERVICE_STOP_PENDING &&
        !ControlService(service, SERVICE_CONTROL_STOP, &st)) {
      DWORD error = GetLastError();
      if (error != ERROR_SERVICE_CANNOT_ACCEPT_CTRL &&
          error != ERROR_SERVICE_NOT_ACTIVE)
        return error;
    }
    if (waited >= timeout)
      return ERROR_SERVICE_REQUEST_TIMEOUT;
    Sleep(SERVICE_STOP_POLL);
    waited += SERVICE_STOP_POLL;
  }
}

unsigned long win_service_uninstall(const char *name)
{
  SC_HANDLE manager, service;
  char key_name[512];
  DWORD error = ERROR_SUCCESS;

  if (!valid_service_name(name))
    return ERROR_INVALID_NAME;
  manager = OpenSCManagerA(NULL, NULL, SC_MANAGER_CONNECT);
  if (!manager)
    return GetLastError();
  service = OpenServiceA(manager, name,
                         SERVICE_STOP | SERVICE_QUERY_STATUS | DELETE_ACCESS);
  if (!service) {
    error = GetLastError();
    CloseServiceHandle(manager);
    return error;
  }
  error = stop_service(service, SERVICE_WAIT_MS);
  if (error == ERROR_SUCCESS && !DeleteService(service))
    error = GetLastError();
  CloseServiceHandle(service);
  CloseServiceHandle(manager);
  if (error == ERROR_SUCCESS) {
    snprintf(key_name, sizeof(key_name), EVENTLOG_KEY "%s", name);
    LONG result = RegDeleteKeyA(HKEY_LOCAL_MACHINE, key_name);
    if (result != ERROR_SUCCESS && result != ERROR_FILE_NOT_FOUND)
      error = (DWORD)result;
  }
  return error;
}

unsigned long win_service_restart_helper(const char *name)
{
  SC_HANDLE manager, service;
  DWORD error = ERROR_SUCCESS;

  if (!valid_service_name(name))
    return ERROR_INVALID_NAME;
  manager = OpenSCManagerA(NULL, NULL, SC_MANAGER_CONNECT);
  if (!manager)
    return GetLastError();
  service = OpenServiceA(manager, name, SERVICE_START | SERVICE_QUERY_STATUS);
  if (!service) {
    error = GetLastError();
    CloseServiceHandle(manager);
    return error;
  }
  error = wait_for_stop(service, 2 * SERVICE_WAIT_MS);
  if (error == ERROR_SUCCESS && !StartServiceA(service, 0, NULL))
    error = GetLastError();
  CloseServiceHandle(service);
  CloseServiceHandle(manager);
  return error;
}

#endif /* _WIN32 */
