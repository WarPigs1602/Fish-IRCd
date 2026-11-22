# Runs a program and stores its standard output in a file.
#   cmake -DEXE=<program> -DOUT=<file> -P RunToFile.cmake
execute_process(
  COMMAND "${EXE}"
  OUTPUT_FILE "${OUT}"
  RESULT_VARIABLE rc)
if(NOT rc EQUAL 0)
  message(FATAL_ERROR "${EXE} failed with exit code ${rc}")
endif()
