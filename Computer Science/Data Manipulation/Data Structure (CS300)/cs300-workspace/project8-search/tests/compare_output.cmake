# Runs APP on the directory INPUT with the queries in QUERIES (separated by |)
# and checks that its output is exactly the contents of EXPECTED.
string(REPLACE "|" ";" queryList "${QUERIES}")
execute_process(COMMAND ${APP} ${INPUT} ${queryList}
  OUTPUT_VARIABLE actual
  ERROR_VARIABLE errors
  RESULT_VARIABLE status)
file(READ ${EXPECTED} expected)
if(NOT status EQUAL 0)
  message(FATAL_ERROR "The program returned ${status}. Errors:\n${errors}")
endif()
if(NOT "${actual}" STREQUAL "${expected}")
  message(FATAL_ERROR "The output differs from ${EXPECTED}.\n--- your output ---\n${actual}--- expected ---\n${expected}")
endif()
