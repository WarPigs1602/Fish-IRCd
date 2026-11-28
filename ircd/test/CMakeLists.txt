set(FISH_IRCD_DIR "${CMAKE_SOURCE_DIR}/ircd")
set(FISH_TEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}")

function(fish_add_posix_test name)
  cmake_parse_arguments(T "" "" "SOURCES" ${ARGN})
  add_executable(${name} ${T_SOURCES})
  target_link_libraries(${name} PRIVATE fish_compile_settings)
  add_dependencies(${name} fish_chattr)
  target_compile_options(${name} PRIVATE -UNDEBUG)
  add_test(NAME ${name} COMMAND ${name})
endfunction()

fish_add_posix_test(cidr_lookups_t SOURCES
  ${FISH_TEST_DIR}/cidr_lookups_t.c ${FISH_TEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/cidr_lookups.c ${FISH_IRCD_DIR}/ircd_alloc.c
  ${FISH_IRCD_DIR}/ircd_string.c)

fish_add_posix_test(ircd_chattr_t SOURCES
  ${FISH_TEST_DIR}/ircd_chattr_t.c ${FISH_TEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/ircd_string.c)

fish_add_posix_test(flagset_t SOURCES
  ${FISH_TEST_DIR}/flagset_t.c)

fish_add_posix_test(ircd_in_addr_t SOURCES
  ${FISH_TEST_DIR}/ircd_in_addr_t.c ${FISH_TEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/ircd_alloc.c ${FISH_IRCD_DIR}/ircd_string.c
  ${FISH_IRCD_DIR}/match.c ${FISH_IRCD_DIR}/numnicks.c)

fish_add_posix_test(ircd_match_t SOURCES
  ${FISH_TEST_DIR}/ircd_match_t.c ${FISH_TEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/ircd_string.c ${FISH_IRCD_DIR}/match.c)

fish_add_posix_test(ircd_string_t SOURCES
  ${FISH_TEST_DIR}/ircd_string_t.c ${FISH_TEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/ircd_string.c)

fish_add_posix_test(ircd_sha1_t SOURCES
  ${FISH_TEST_DIR}/ircd_sha1_t.c ${FISH_IRCD_DIR}/ircd_sha1.c)

fish_add_posix_test(msgq_excise_t SOURCES
  ${FISH_TEST_DIR}/msgq_excise_t.c ${FISH_TEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/msgq.c ${FISH_IRCD_DIR}/ircd_snprintf.c
  ${FISH_IRCD_DIR}/ircd_alloc.c ${FISH_IRCD_DIR}/ircd_string.c)

fish_add_posix_test(ircd_crypt_t SOURCES
  ${FISH_TEST_DIR}/ircd_crypt_t.c ${FISH_TEST_DIR}/test_stub.c
  ${FISH_IRCD_DIR}/ircd_crypt.c ${FISH_IRCD_DIR}/ircd_crypt_pbkdf2.c
  ${FISH_IRCD_DIR}/ircd_crypt_native.c ${FISH_IRCD_DIR}/ircd_crypt_plain.c
  ${FISH_IRCD_DIR}/ircd_crypt_smd5.c ${FISH_IRCD_DIR}/ircd_md5.c
  ${FISH_IRCD_DIR}/ircd_alloc.c ${FISH_IRCD_DIR}/ircd_string.c)
target_link_libraries(ircd_crypt_t PRIVATE OpenSSL::Crypto ${FISH_SYSTEM_LIBRARIES})
add_test(NAME umkpasswd_pbkdf2
  COMMAND "${CMAKE_COMMAND}" "-DGENERATOR=$<TARGET_FILE:umkpasswd>"
          "-DCHECKER=$<TARGET_FILE:ircd_crypt_t>"
          -P "${CMAKE_SOURCE_DIR}/cmake/TestPasswordGenerator.cmake")
