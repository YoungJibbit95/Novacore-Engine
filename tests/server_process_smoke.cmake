# Check the actual server process, including its exit status and world counter.
function(check_run ticks)
    execute_process(COMMAND "${SERVER}" ${ARGN}
        RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE error TIMEOUT 15)
    if(NOT status STREQUAL "0")
        message(FATAL_ERROR "Server exited with ${status}\n${output}\n${error}")
    endif()
    string(REGEX MATCHALL "Dedicated server startup" starts "${output}")
    string(REGEX MATCHALL "Dedicated server shutdown" stops "${output}")
    if(NOT starts STREQUAL "Dedicated server startup" OR
       NOT stops STREQUAL "Dedicated server shutdown" OR
       NOT output MATCHES "Dedicated server shutdown ticks=${ticks}([\r\n]|$)")
        message(FATAL_ERROR "Expected one startup, one shutdown and ${ticks} world ticks\n${output}")
    endif()
endfunction()

function(check_invalid)
    execute_process(COMMAND "${SERVER}" ${ARGN}
        RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE error TIMEOUT 5)
    if(NOT status STREQUAL "2" OR NOT error MATCHES "Usage: " OR output MATCHES "Dedicated server startup")
        message(FATAL_ERROR "Invalid arguments [${ARGN}] returned ${status}\n${output}\n${error}")
    endif()
endfunction()

check_run(3 --ticks 3)
check_run(120)
check_invalid(--ticks)
check_invalid(--ticks 0)
check_invalid(--ticks -1)
check_invalid(--ticks 3x)
check_invalid(--ticks 18446744073709551616)
check_invalid(--forever --ticks 4)
check_invalid(--unknown)
