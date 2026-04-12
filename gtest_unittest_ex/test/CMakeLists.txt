cmake_minimum_required(VERSION 3.10)
project(ex_ut)

# Enable coverage by configuring with -DENABLE_COVERAGE=ON
option(ENABLE_COVERAGE "Enable gcovr coverage report generation" OFF)

add_definitions(-DUNIT_TEST)

enable_testing()

find_package(GTest QUIET)
find_package(Threads REQUIRED)

if(NOT TARGET GTest::gmock_main AND NOT TARGET gmock_main)
    add_subdirectory(/usr/src/googletest ${CMAKE_CURRENT_BINARY_DIR}/googletest-build EXCLUDE_FROM_ALL)
endif()

find_program(GCOVR_EXECUTABLE gcovr)
if(ENABLE_COVERAGE)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(-O0 -g --coverage)
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
    else()
        message(WARNING "Coverage enabled, but compiler does not support gcov coverage flags.")
    endif()
    if(NOT GCOVR_EXECUTABLE)
        message(WARNING "gcovr executable not found. Coverage target will be available, but report generation may fail.")
    endif()
endif()

set(EX_TEST_SRC_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/efuse_check_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/efuse_check.cpp
)

add_executable(unit_ex ${EX_TEST_SRC_FILES})

target_include_directories(unit_ex
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(unit_ex
    PRIVATE
    $<$<TARGET_EXISTS:GTest::gmock_main>:GTest::gmock_main>
    $<$<NOT:$<TARGET_EXISTS:GTest::gmock_main>>:gmock_main>
    Threads::Threads
)

if(ENABLE_COVERAGE AND GCOVR_EXECUTABLE)
    set(COVERAGE_OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/coverage)
    add_custom_target(coverage
        COMMAND ${CMAKE_COMMAND} -E make_directory ${COVERAGE_OUTPUT_DIR}
        COMMAND ${GCOVR_EXECUTABLE} --root ${CMAKE_CURRENT_SOURCE_DIR}/.. --exclude ${CMAKE_CURRENT_SOURCE_DIR}/src --xml ${COVERAGE_OUTPUT_DIR}/coverage.xml --html --html-details --output ${COVERAGE_OUTPUT_DIR}/coverage.html
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        DEPENDS unit_ex
        COMMENT "Generating coverage report with gcovr (excluding test sources)"
        VERBATIM)
elseif(ENABLE_COVERAGE AND NOT GCOVR_EXECUTABLE)
    add_custom_target(coverage
        COMMAND ${CMAKE_COMMAND} -E echo "gcovr not found. Install gcovr or disable ENABLE_COVERAGE."
        COMMENT "Coverage target configured but gcovr is missing"
        VERBATIM)
else()
    add_custom_target(coverage
        COMMAND ${CMAKE_COMMAND} -E echo "Coverage is disabled. Reconfigure with -DENABLE_COVERAGE=ON."
        COMMENT "Coverage target disabled"
        VERBATIM)
endif()

add_test(NAME unit_ex COMMAND unit_ex)
