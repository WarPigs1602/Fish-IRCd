# Unit tests for the Windows build.
set(FISH_IRCD_DIR "${CMAKE_SOURCE_DIR}/ircd")
set(FISH_UTEST_DIR "${CMAKE_SOURCE_DIR}/ircd/test")

function(fish_add_test name)
  cmake_parse_arguments(T "" "" "SOURCES" ${ARGN})
  add_executable(${name} ${T_SOURCES})
  target_link_libraries(${name} PRIVATE fish_compat)
  add_dependencies(${name} fish_chattr)
  # The tests keep real work inside assert(), so assertions must stay enabled.
  if(MSVC)
    target_compile_options(${name} PRIVATE /UNDEBUG)
  else()
    target_compile_options(${name} PRIVATE -UNDEBUG)
  endif()
  if(MSVC)
    set_property(TARGET ${name} PROPERTY
      MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
  endif()
  add_test(NAME ${name} COMMAND ${name})
endfunction()

fish_add_test(compat_t SOURCES compat_t.c)

fish_add_test(ircd_chattr_t SOURCES
  ${FISH_UTEST_DIR}/ircd_chattr_t.c ${FISH_UTEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/ircd_string.c)

fish_add_test(flagset_t SOURCES
  ${FISH_UTEST_DIR}/flagset_t.c)

fish_add_test(ircd_string_t SOURCES
  ${FISH_UTEST_DIR}/ircd_string_t.c ${FISH_UTEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/ircd_string.c)

fish_add_test(ircd_sha1_t SOURCES
  ${FISH_UTEST_DIR}/ircd_sha1_t.c ${FISH_IRCD_DIR}/ircd_sha1.c)

fish_add_test(ircd_in_addr_t SOURCES
  ${FISH_UTEST_DIR}/ircd_in_addr_t.c ${FISH_UTEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/ircd_alloc.c ${FISH_IRCD_DIR}/ircd_string.c
  ${FISH_IRCD_DIR}/match.c ${FISH_IRCD_DIR}/numnicks.c)

fish_add_test(cidr_lookups_t SOURCES
  ${FISH_UTEST_DIR}/cidr_lookups_t.c ${FISH_UTEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/cidr_lookups.c ${FISH_IRCD_DIR}/ircd_alloc.c
  ${FISH_IRCD_DIR}/ircd_string.c)

fish_add_test(msgq_excise_t SOURCES
  ${FISH_UTEST_DIR}/msgq_excise_t.c ${FISH_UTEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/msgq.c ${FISH_IRCD_DIR}/ircd_snprintf.c
  ${FISH_IRCD_DIR}/ircd_alloc.c ${FISH_IRCD_DIR}/ircd_string.c)

fish_add_test(ircd_crypt_t SOURCES
  ${FISH_UTEST_DIR}/ircd_crypt_t.c ${FISH_UTEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/ircd_crypt.c ${FISH_IRCD_DIR}/ircd_crypt_pbkdf2.c
  ${FISH_IRCD_DIR}/ircd_crypt_native.c ${FISH_IRCD_DIR}/ircd_crypt_plain.c
  ${FISH_IRCD_DIR}/ircd_crypt_smd5.c ${FISH_IRCD_DIR}/ircd_md5.c
  ${FISH_IRCD_DIR}/ircd_alloc.c ${FISH_IRCD_DIR}/ircd_string.c)
target_link_libraries(ircd_crypt_t PRIVATE OpenSSL::Crypto)
add_test(NAME umkpasswd_pbkdf2
  COMMAND "${CMAKE_COMMAND}" "-DGENERATOR=$<TARGET_FILE:umkpasswd>"
          "-DCHECKER=$<TARGET_FILE:ircd_crypt_t>"
          -P "${CMAKE_SOURCE_DIR}/cmake/TestPasswordGenerator.cmake")

fish_add_test(ircd_match_t SOURCES
  ${FISH_UTEST_DIR}/ircd_match_t.c ${FISH_UTEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/ircd_string.c ${FISH_IRCD_DIR}/match.c)

# Starts ircd.exe and drives a few IRC sessions over the loopback interface.
find_program(FISH_POWERSHELL NAMES powershell pwsh)
if(FISH_POWERSHELL)
  set(FISH_SMOKE_OPTIONS)
  if(FISH_ENABLE_DEBUGMODE)
    list(APPEND FISH_SMOKE_OPTIONS -DebugLogging -DebugLogPath "${FISH_LPATH}")
  endif()
  add_test(NAME ircd_smoke
    COMMAND "${FISH_POWERSHELL}" -NoProfile -ExecutionPolicy Bypass
            -File "${CMAKE_CURRENT_SOURCE_DIR}/smoke.ps1"
            -Exe "$<TARGET_FILE:ircd>"
            -Generator "$<TARGET_FILE:umkpasswd>"
            -IAuthHelper "$<TARGET_FILE:compat_t>"
            -WorkDir "${CMAKE_CURRENT_BINARY_DIR}/smoke"
            ${FISH_SMOKE_OPTIONS})
  if(FISH_ENABLE_TLS)
    add_test(NAME tls_prehandshake_rejection
      COMMAND "${FISH_POWERSHELL}" -NoProfile -ExecutionPolicy Bypass
              -File "${CMAKE_CURRENT_SOURCE_DIR}/tls_rejection.ps1"
              -Exe "$<TARGET_FILE:ircd>"
              -CertDir "${CMAKE_SOURCE_DIR}/tests/docker/certs"
              -WorkDir "${CMAKE_CURRENT_BINARY_DIR}/tls-rejection")
  endif()
endif()
