# Fish-IRCd -- CMake build for POSIX and Windows.
#
#   cmake --preset msvc  && cmake --build --preset msvc-release
#   cmake --preset mingw && cmake --build --preset mingw-release
#   cmake --preset posix && cmake --build --preset posix-release
#
cmake_minimum_required(VERSION 3.21)

# Keep the CMake project version aligned with the version in the server.
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/include/patchlevel.h"
  _fish_version_line REGEX "^#define FISH_IRC_VERSION ")
if(_fish_version_line MATCHES "\"Fish-IRCd\\(([^)]*)\\)\"")
  set(FISH_VERSION "${CMAKE_MATCH_1}")
else()
  message(FATAL_ERROR "Could not read the Fish-IRCd version from include/patchlevel.h.")
endif()
string(REGEX REPLACE "[^0-9.].*$" "" _fish_numeric_version "${FISH_VERSION}")

project(FishIRCd VERSION ${_fish_numeric_version} LANGUAGES C)

if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
  if(WIN32)
    set(_fish_home "$ENV{USERPROFILE}")
  else()
    set(_fish_home "$ENV{HOME}")
  endif()
  if(NOT IS_ABSOLUTE "${_fish_home}")
    message(FATAL_ERROR "Cannot determine an absolute home directory; set CMAKE_INSTALL_PREFIX explicitly.")
  endif()
  file(TO_CMAKE_PATH "${_fish_home}" _fish_home)
  set(CMAKE_INSTALL_PREFIX "${_fish_home}" CACHE PATH "Install path prefix" FORCE)
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
if(NOT DEFINED CMAKE_INSTALL_LIBDIR)
  set(CMAKE_INSTALL_LIBDIR "lib" CACHE PATH "Object code libraries")
endif()
include(GNUInstallDirs)
include(CheckCSourceCompiles)
include(CheckFunctionExists)
include(CheckIncludeFile)
include(CheckLibraryExists)
include(CheckSymbolExists)
include(CheckTypeSize)

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------
if(WIN32)
  set(_fish_default_max_connections 4096)
  set(_fish_default_spath "ircd.exe")
  set(_fish_default_domain ".")
else()
  set(_fish_default_max_connections 16384)
  set(_fish_default_spath "${CMAKE_INSTALL_FULL_BINDIR}/ircd")
  set(_fish_default_domain ".")
  if(EXISTS "/etc/resolv.conf")
    file(STRINGS "/etc/resolv.conf" _fish_domain_lines
      REGEX "^domain[ \t]+[^ \t#]+")
    if(NOT _fish_domain_lines)
      file(STRINGS "/etc/resolv.conf" _fish_domain_lines
        REGEX "^search[ \t]+[^ \t#]+")
    endif()
    if(_fish_domain_lines)
      list(GET _fish_domain_lines 0 _fish_domain_line)
      string(REGEX REPLACE "^(domain|search)[ \t]+([^ \t#]+).*$" "\\2"
        _fish_default_domain "${_fish_domain_line}")
    endif()
  endif()
endif()

set(_fish_default_dpath "${CMAKE_INSTALL_FULL_LIBDIR}")
set(FISH_MAX_CONNECTIONS "${_fish_default_max_connections}" CACHE STRING "Maximum number of simultaneous connections")
set(FISH_DPATH "${_fish_default_dpath}" CACHE STRING "Data directory the server changes to at startup")
set(FISH_CPATH "ircd.conf" CACHE STRING "Default configuration file name")
set(FISH_LPATH "ircd.log" CACHE STRING "Debug log file name")
set(FISH_DOMAINNAME "${_fish_default_domain}" CACHE STRING "Default domain name suffix")
set(FISH_SPATH "${_fish_default_spath}" CACHE STRING "Fallback path of the executable used for restarts")
option(FISH_ENABLE_DEBUGMODE "Compile in the debugging code (DEBUGMODE)" OFF)
option(FISH_BUILD_TESTS "Build the unit tests (ctest)" ON)
if(WIN32)
  option(FISH_ENABLE_TLS "Build with OpenSSL TLS support" OFF)
endif()
if(FISH_MAX_CONNECTIONS LESS 32)
  message(FATAL_ERROR "FISH_MAX_CONNECTIONS must be at least 32.")
endif()

if(NOT WIN32)
  set(FISH_TLS_BACKEND "AUTO" CACHE STRING "TLS backend: AUTO, NONE, OPENSSL, GNUTLS, or LIBTLS")
  set_property(CACHE FISH_TLS_BACKEND PROPERTY STRINGS AUTO NONE OPENSSL GNUTLS LIBTLS)
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
  set(FISH_SIZEOF_VOID_P 8)
else()
  set(FISH_SIZEOF_VOID_P 4)
endif()

# ---------------------------------------------------------------------------
# POSIX feature detection
# ---------------------------------------------------------------------------
if(NOT WIN32)
  foreach(header IN ITEMS
      crypt.h inttypes.h stdint.h poll.h sys/devpoll.h sys/epoll.h
      sys/event.h sys/param.h sys/resource.h sys/time.h sys/times.h unistd.h
      stdio.h stdlib.h string.h sys/stat.h sys/types.h)
    string(MAKE_C_IDENTIFIER "${header}" header_id)
    string(TOUPPER "${header_id}" header_id)
    check_include_file("${header}" "HAVE_${header_id}")
  endforeach()

  check_symbol_exists(O_NONBLOCK fcntl.h FISH_HAVE_O_NONBLOCK)
  if(NOT FISH_HAVE_O_NONBLOCK)
    message(FATAL_ERROR "POSIX builds require O_NONBLOCK for non-blocking sockets.")
  endif()
  set(NBLOCK_POSIX 1)

  check_c_source_compiles(
    "#include <stdarg.h>\nint main(void) { va_list a, b; va_copy(a, b); return 0; }"
    HAVE_VA_COPY)
  check_c_source_compiles(
    "#include <stdarg.h>\nint main(void) { va_list a, b; __va_copy(a, b); return 0; }"
    HAVE___VA_COPY)
  check_symbol_exists(setrlimit sys/resource.h HAVE_SETRLIMIT)
  check_symbol_exists(getrusage sys/resource.h HAVE_GETRUSAGE)
  check_symbol_exists(times sys/times.h HAVE_TIMES)
  check_symbol_exists(kqueue "sys/types.h;sys/event.h" FISH_HAVE_KQUEUE)
  check_symbol_exists(epoll_create sys/epoll.h FISH_HAVE_EPOLL_CREATE)
  check_c_source_compiles(
    "#include <sys/types.h>\n#include <netinet/in.h>\nint main(void) { struct sockaddr_in6 addr; return (int)sizeof(addr); }"
    FISH_HAVE_SOCKADDR_IN6)
  check_type_size("short" SIZEOF_SHORT LANGUAGE C)
  check_type_size("int" SIZEOF_INT LANGUAGE C)
  check_type_size("long" SIZEOF_LONG LANGUAGE C)
  check_type_size("long long" SIZEOF_LONG_LONG LANGUAGE C)
  check_type_size("void *" SIZEOF_VOID_P LANGUAGE C)
  set(CMAKE_EXTRA_INCLUDE_FILES stdint.h)
  check_type_size("int64_t" SIZEOF_INT64_T LANGUAGE C)
  unset(CMAKE_EXTRA_INCLUDE_FILES)

  check_function_exists(crypt FISH_HAVE_CRYPT_IN_LIBC)
  find_library(FISH_CRYPT_LIBRARY NAMES crypt descrypt)
  if(NOT FISH_HAVE_CRYPT_IN_LIBC AND FISH_CRYPT_LIBRARY)
    set(CMAKE_REQUIRED_LIBRARIES "${FISH_CRYPT_LIBRARY}")
    check_function_exists(crypt FISH_HAVE_CRYPT_IN_LIBRARY)
    unset(CMAKE_REQUIRED_LIBRARIES)
  endif()
  if(NOT FISH_HAVE_CRYPT_IN_LIBC AND NOT FISH_HAVE_CRYPT_IN_LIBRARY)
    message(FATAL_ERROR "Could not find crypt(); install libcrypt or use a platform that provides it.")
  endif()

  check_library_exists(socket socket "" FISH_HAVE_SOCKET_LIBRARY)
  check_library_exists(nsl gethostbyname "" FISH_HAVE_NSL_LIBRARY)

  set(FISH_USE_POLL_DEFAULT ON)
  option(FISH_USE_POLL "Enable the poll() event engine" ${FISH_USE_POLL_DEFAULT})
  if(FISH_USE_POLL AND NOT HAVE_POLL_H)
    message(STATUS "poll.h not found; disabling the poll() event engine")
    set(FISH_USE_POLL OFF)
  endif()

  if(HAVE_SYS_DEVPOLL_H)
    set(USE_DEVPOLL 1)
  endif()
  if(HAVE_SYS_EVENT_H AND FISH_HAVE_KQUEUE)
    set(USE_KQUEUE 1)
  endif()
  if(HAVE_SYS_EPOLL_H)
    set(USE_EPOLL 1)
    if(NOT FISH_HAVE_EPOLL_CREATE)
      set(EPOLL_NEED_BODY 1)
    endif()
  endif()
  if(FISH_USE_POLL)
    set(USE_POLL 1)
  endif()
  if(CMAKE_SYSTEM_NAME STREQUAL "SunOS")
    set(IRCU_SOLARIS 1)
  endif()
  if(FISH_HAVE_SOCKADDR_IN6)
    set(IPV6 1)
  endif()
endif()

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------
find_package(OpenSSL REQUIRED COMPONENTS Crypto)
set(FISH_TLS_SOURCE tls_none.c)
if(WIN32)
  if(FISH_ENABLE_TLS)
    find_package(OpenSSL REQUIRED)
    set(FISH_TLS_SOURCE tls_openssl.c)
    set(FISH_TLS_LIBRARIES OpenSSL::SSL OpenSSL::Crypto)
    if(OPENSSL_VERSION VERSION_GREATER_EQUAL "1.1.1")
      set(HAVE_SSL_SET_CIPHERSUITES 1)
    endif()
  endif()
else()
  string(TOUPPER "${FISH_TLS_BACKEND}" FISH_TLS_BACKEND)
  set(_fish_tls_backends AUTO NONE OPENSSL GNUTLS LIBTLS)
  if(NOT FISH_TLS_BACKEND IN_LIST _fish_tls_backends)
    message(FATAL_ERROR "Invalid FISH_TLS_BACKEND=${FISH_TLS_BACKEND}; choose AUTO, NONE, OPENSSL, GNUTLS, or LIBTLS.")
  endif()

  if(FISH_TLS_BACKEND STREQUAL "AUTO")
    find_package(OpenSSL QUIET)
    if(OpenSSL_FOUND)
      set(FISH_TLS_BACKEND OPENSSL)
    else()
      find_package(PkgConfig QUIET)
      if(PkgConfig_FOUND)
        pkg_check_modules(GNUTLS QUIET IMPORTED_TARGET gnutls)
      endif()
      if(GNUTLS_FOUND)
        set(FISH_TLS_BACKEND GNUTLS)
      else()
        find_path(FISH_LIBTLS_INCLUDE_DIR tls.h)
        find_library(FISH_LIBTLS_LIBRARY NAMES tls)
        if(FISH_LIBTLS_INCLUDE_DIR AND FISH_LIBTLS_LIBRARY)
          set(FISH_TLS_BACKEND LIBTLS)
        else()
          set(FISH_TLS_BACKEND NONE)
        endif()
      endif()
    endif()
  endif()

  if(FISH_TLS_BACKEND STREQUAL "OPENSSL")
    find_package(OpenSSL REQUIRED)
    set(FISH_TLS_SOURCE tls_openssl.c)
    set(FISH_TLS_LIBRARIES OpenSSL::SSL OpenSSL::Crypto)
    if(OPENSSL_VERSION VERSION_GREATER_EQUAL "1.1.1")
      set(HAVE_SSL_SET_CIPHERSUITES 1)
    endif()
  elseif(FISH_TLS_BACKEND STREQUAL "GNUTLS")
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GNUTLS REQUIRED IMPORTED_TARGET gnutls)
    set(FISH_TLS_SOURCE tls_gnutls.c)
    set(FISH_TLS_LIBRARIES PkgConfig::GNUTLS)
  elseif(FISH_TLS_BACKEND STREQUAL "LIBTLS")
    find_path(FISH_LIBTLS_INCLUDE_DIR tls.h REQUIRED)
    find_library(FISH_LIBTLS_LIBRARY NAMES tls REQUIRED)
    set(FISH_TLS_SOURCE tls_libtls.c)
    set(FISH_TLS_INCLUDE_DIRS "${FISH_LIBTLS_INCLUDE_DIR}")
    set(FISH_TLS_LIBRARIES "${FISH_LIBTLS_LIBRARY}")
  endif()
  message(STATUS "Fish-IRCd TLS backend: ${FISH_TLS_BACKEND}")
endif()
if(FISH_ENABLE_DEBUGMODE)
  set(DEBUGMODE 1)
endif()
set(FORCEINLINE 1)
set(STDC_HEADERS 1)

# ---------------------------------------------------------------------------
# Generated files
# ---------------------------------------------------------------------------
set(FISH_GEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(MAKE_DIRECTORY "${FISH_GEN_DIR}")

if(WIN32)
  configure_file("${CMAKE_CURRENT_SOURCE_DIR}/windows/config.h.in"
                 "${FISH_GEN_DIR}/config.h")
else()
  configure_file("${CMAKE_CURRENT_SOURCE_DIR}/cmake/config_posix.h.in"
                 "${FISH_GEN_DIR}/config.h")
endif()

# ircd-patch normally writes this header into the source tree.
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/include/patchlist.h")
  file(WRITE "${FISH_GEN_DIR}/patchlist.h"
       "/* This file was automatically generated by ircd-patch */\n#define PATCHLIST \"\"\n")
endif()

# POSIX builds require bison; Windows can use the checked-in generated parser.
if(WIN32)
  find_package(BISON QUIET)
else()
  find_package(BISON REQUIRED)
endif()
set(FISH_PARSER_C "${FISH_GEN_DIR}/ircd_parser.c")
set(FISH_PARSER_H "${FISH_GEN_DIR}/ircd_parser.h")
if(BISON_FOUND)
  add_custom_command(
    OUTPUT "${FISH_PARSER_C}" "${FISH_PARSER_H}"
    COMMAND "${BISON_EXECUTABLE}" -d -o "${FISH_PARSER_C}" --defines=${FISH_PARSER_H}
            "${CMAKE_CURRENT_SOURCE_DIR}/ircd/ircd_parser.y"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/ircd/ircd_parser.y"
    COMMENT "Generating ircd_parser.c with bison"
    VERBATIM)
else()
  message(STATUS "bison not found: using pre-generated windows/generated/ircd_parser.c")
  add_custom_command(
    OUTPUT "${FISH_PARSER_C}" "${FISH_PARSER_H}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/windows/generated/ircd_parser.c" "${FISH_PARSER_C}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/windows/generated/ircd_parser.h" "${FISH_PARSER_H}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/windows/generated/ircd_parser.c"
            "${CMAKE_CURRENT_SOURCE_DIR}/windows/generated/ircd_parser.h"
    COMMENT "Copying pre-generated ircd_parser.c"
    VERBATIM)
endif()

# ---------------------------------------------------------------------------
# Common compile settings
# ---------------------------------------------------------------------------
set(FISH_INCLUDE_DIRS
  "${FISH_GEN_DIR}"
  "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_library(fish_compile_settings INTERFACE)
target_include_directories(fish_compile_settings INTERFACE ${FISH_INCLUDE_DIRS})
target_compile_definitions(fish_compile_settings INTERFACE IRCU2_BUILD)

if(WIN32)
  target_include_directories(fish_compile_settings INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/windows/compat"
    "${CMAKE_CURRENT_SOURCE_DIR}/windows/include")
  target_compile_definitions(fish_compile_settings INTERFACE
    _WIN32_WINNT=0x0A00
    WIN32_LEAN_AND_MEAN
    _CRT_SECURE_NO_WARNINGS
    _CRT_NONSTDC_NO_WARNINGS
    _WINSOCK_DEPRECATED_NO_WARNINGS)
endif()

if(MSVC)
  target_include_directories(fish_compile_settings INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/windows/msvc/include")
  target_compile_options(fish_compile_settings INTERFACE
    /utf-8 /FIwin32_compat.h /W3
    # The code base predates C99 conversions rules; keep the log readable.
    /wd4018 /wd4244 /wd4267 /wd4305 /wd4996 /wd4090 /wd4133 /wd4146 /wd4047
    /wd4024 /wd4022 /wd4028 /wd4013)
elseif(MINGW)
  # MinGW-w64 provides its own unistd.h, sys/time.h, ...; the shims come last.
  target_compile_options(fish_compile_settings INTERFACE
    -include win32_compat.h -Wall -Wno-unused-function -Wno-unused-variable
    "SHELL:-idirafter ${CMAKE_CURRENT_SOURCE_DIR}/windows/include")
else()
  target_compile_options(fish_compile_settings INTERFACE -g -Wall)
endif()

if(WIN32)
  # POSIX emulation (fd table, errno mapping, getopt, signals, regex, ...).
  add_library(fish_compat STATIC
    windows/compat/win32_compat.c
    windows/compat/win32_service.c
    windows/compat/win32_regex.c)
  # The service control API needs the complete Windows headers.
  set_source_files_properties(windows/compat/win32_service.c
    PROPERTIES COMPILE_DEFINITIONS FISH_FULL_WINDOWS_H)
  target_link_libraries(fish_compat PUBLIC fish_compile_settings ws2_32 iphlpapi advapi32)
endif()

# ---------------------------------------------------------------------------
# Generated character table
# ---------------------------------------------------------------------------
add_executable(table_gen ircd/table_gen.c)
target_link_libraries(table_gen PRIVATE fish_compile_settings)
if(MSVC)
  set_property(TARGET table_gen PROPERTY
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
set(FISH_CHATTR_C "${FISH_GEN_DIR}/chattr.tab.c")
add_custom_command(
  OUTPUT "${FISH_CHATTR_C}"
  COMMAND "${CMAKE_COMMAND}" "-DEXE=$<TARGET_FILE:table_gen>" "-DOUT=${FISH_CHATTR_C}"
          -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/RunToFile.cmake"
  DEPENDS table_gen "${CMAKE_CURRENT_SOURCE_DIR}/cmake/RunToFile.cmake"
  COMMENT "Generating chattr.tab.c"
  VERBATIM)
# ircd_string.c includes chattr.tab.c; every target using it depends on this.
add_custom_target(fish_chattr DEPENDS "${FISH_CHATTR_C}")
set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/ircd/ircd_string.c"
  PROPERTIES OBJECT_DEPENDS "${FISH_CHATTR_C}")

# ---------------------------------------------------------------------------
# Programs
# ---------------------------------------------------------------------------
set(FISH_IRCD_SOURCES
  IPcheck.c channel.c cidr_lookups.c cloak.c class.c client.c crule.c dbuf.c
  destruct_event.c fileio.c gline.c hash.c history.c ircd.c ircd_alloc.c
  ircd_crypt.c ircd_events.c ircd_features.c ircd_lexer.c ircd_log.c
  ircd_netconf.c ircd_relay.c ircd_reply.c ircd_res.c ircd_reslib.c
  ircd_signal.c ircd_snprintf.c ircd_string.c jupe.c list.c listener.c
  m_account.c m_admin.c m_asll.c m_away.c m_batch.c m_multiline.c capture.c
  m_chathistory.c m_burst.c m_cap.c m_check.c m_clearmode.c m_close.c
  m_config.c m_connect.c m_cprivmsg.c m_create.c m_defaults.c m_destruct.c
  m_desynch.c m_die.c m_endburst.c m_error.c m_get.c m_gline.c m_help.c
  m_info.c m_invite.c m_ison.c m_join.c m_jupe.c m_kick.c m_kill.c m_knock.c
  m_links.c m_list.c m_lusers.c m_map.c m_mode.c m_motd.c m_names.c m_nick.c
  m_notice.c m_oper.c m_opmode.c m_part.c m_pass.c m_ping.c m_pong.c
  m_tagmsg.c m_privmsg.c m_privs.c m_proto.c m_pseudo.c m_quit.c m_rehash.c
  m_reset.c m_restart.c m_rping.c m_rpong.c m_sasl.c m_sethost.c m_server.c
  m_set.c m_settime.c m_silence.c m_sline.c m_squit.c m_stats.c m_time.c
  m_topic.c m_trace.c m_uping.c m_user.c m_userhost.c m_userip.c m_version.c
  m_wallchops.c m_wallops.c m_wallusers.c m_wallvoices.c m_webirc.c m_who.c
  m_whois.c m_whowas.c m_xquery.c m_xreply.c match.c memdebug.c motd.c msgq.c
  msg_tag.c numnicks.c opercmds.c packet.c parse.c querycmds.c random.c
  s_auth.c s_bsd.c s_conf.c s_debug.c s_err.c s_misc.c s_numeric.c s_serv.c
  s_stats.c s_user.c sasl.c send.c sline.c uping.c userload.c websocket.c
  whocmds.c whowas.c ircd_md5.c ircd_sha1.c ircd_crypt_plain.c
  ircd_crypt_smd5.c ircd_crypt_native.c ircd_crypt_pbkdf2.c)
list(TRANSFORM FISH_IRCD_SOURCES PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/ircd/")
# The resolver reads the DNS servers through the IP helper API, whose headers
# need the complete Windows headers.
if(WIN32)
  set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/ircd/ircd_reslib.c"
    PROPERTIES COMPILE_DEFINITIONS FISH_FULL_WINDOWS_H)
endif()

# umkpasswd is a separate program (no version stamping at build time).
set(FISH_UMKPASSWD_SOURCES
  ircd_md5.c ircd_crypt_plain.c ircd_crypt_smd5.c ircd_crypt_native.c ircd_crypt_pbkdf2.c
  ircd_alloc.c ircd_string.c memdebug.c umkpasswd.c)
list(TRANSFORM FISH_UMKPASSWD_SOURCES PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/ircd/")

# version.c is regenerated on every build.
set(FISH_VERSION_C "${FISH_GEN_DIR}/version.c")
add_custom_target(fish_version
  COMMAND "${CMAKE_COMMAND}" "-DSRC_DIR=${CMAKE_CURRENT_SOURCE_DIR}" "-DOUT=${FISH_VERSION_C}"
          -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/GenerateVersion.cmake"
  BYPRODUCTS "${FISH_VERSION_C}"
  COMMENT "Generating version.c"
  VERBATIM)

add_custom_target(fish_parser DEPENDS "${FISH_PARSER_C}" "${FISH_PARSER_H}")
set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/ircd/ircd_lexer.c"
  PROPERTIES OBJECT_DEPENDS "${FISH_PARSER_H}")

if(WIN32)
  set(FISH_OS_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/ircd/os_win32.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/ircd/engine_wsapoll.c")
  set(FISH_ENGINE_SOURCES)
else()
  set(FISH_OS_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/ircd/os_generic.c")
  if(USE_POLL)
    set(FISH_ENGINE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/ircd/engine_poll.c")
  else()
    set(FISH_ENGINE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/ircd/engine_select.c")
  endif()
  foreach(engine IN ITEMS epoll kqueue devpoll)
    string(TOUPPER "${engine}" engine_upper)
    if(USE_${engine_upper})
      list(APPEND FISH_ENGINE_SOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/ircd/engine_${engine}.c")
    endif()
  endforeach()
endif()

add_executable(ircd
  ${FISH_IRCD_SOURCES}
  ${FISH_OS_SOURCES}
  ${FISH_ENGINE_SOURCES}
  "${CMAKE_CURRENT_SOURCE_DIR}/ircd/${FISH_TLS_SOURCE}"
  "${FISH_PARSER_C}"
  "${FISH_VERSION_C}")
set_source_files_properties("${FISH_VERSION_C}" "${FISH_PARSER_C}" PROPERTIES GENERATED TRUE)
add_dependencies(ircd fish_version fish_parser fish_chattr)
target_link_libraries(ircd PRIVATE fish_compile_settings OpenSSL::Crypto)
if(WIN32)
  target_link_libraries(ircd PRIVATE fish_compat)
else()
  set(FISH_SYSTEM_LIBRARIES)
  if(FISH_HAVE_SOCKET_LIBRARY)
    list(APPEND FISH_SYSTEM_LIBRARIES socket)
  endif()
  if(FISH_HAVE_NSL_LIBRARY)
    list(APPEND FISH_SYSTEM_LIBRARIES nsl)
  endif()
  if(FISH_CRYPT_LIBRARY)
    list(APPEND FISH_SYSTEM_LIBRARIES "${FISH_CRYPT_LIBRARY}")
  endif()
  if(FISH_SYSTEM_LIBRARIES)
    target_link_libraries(ircd PRIVATE ${FISH_SYSTEM_LIBRARIES})
  endif()
endif()
if(FISH_TLS_LIBRARIES)
  target_link_libraries(ircd PRIVATE ${FISH_TLS_LIBRARIES})
endif()
if(FISH_TLS_INCLUDE_DIRS)
  target_include_directories(ircd PRIVATE ${FISH_TLS_INCLUDE_DIRS})
endif()
if(WIN32 AND NOT MSVC)
  # Self-contained executables: no dependency on the MinGW runtime DLLs.
  target_link_options(ircd PRIVATE -static)
endif()

add_executable(umkpasswd ${FISH_UMKPASSWD_SOURCES})
add_dependencies(umkpasswd fish_chattr)
target_link_libraries(umkpasswd PRIVATE fish_compile_settings OpenSSL::Crypto)
if(WIN32)
  target_link_libraries(umkpasswd PRIVATE fish_compat)
else()
  if(FISH_SYSTEM_LIBRARIES)
    target_link_libraries(umkpasswd PRIVATE ${FISH_SYSTEM_LIBRARIES})
  endif()
endif()

add_executable(convert-conf "${CMAKE_CURRENT_SOURCE_DIR}/ircd/convert-conf.c")
target_link_libraries(convert-conf PRIVATE fish_compile_settings)
if(WIN32)
  target_link_libraries(convert-conf PRIVATE fish_compat)
endif()

if(MSVC)
  # Console programs; keep the CRT statically linked so the .exe is relocatable.
  set_property(TARGET ircd umkpasswd convert-conf PROPERTY
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
  set_property(TARGET fish_compat table_gen PROPERTY
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------
if(FISH_BUILD_TESTS)
  enable_testing()
  if(WIN32)
    add_subdirectory(windows/test)
  else()
    add_subdirectory(ircd/test "${CMAKE_CURRENT_BINARY_DIR}/tests")
  endif()
endif()

# ---------------------------------------------------------------------------
# Install
# ---------------------------------------------------------------------------
install(TARGETS ircd umkpasswd convert-conf RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
install(FILES doc/example.conf DESTINATION "${CMAKE_INSTALL_LIBDIR}")
if(NOT WIN32)
  install(FILES README.md LICENSE DESTINATION "${CMAKE_INSTALL_DATADIR}/doc/fish-ircd")
endif()
