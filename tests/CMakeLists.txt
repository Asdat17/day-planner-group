# ------------------------------------------------------------
# Unit tests (Qt Test). Run with ctest or the VS Code
# Testing sidebar.
# ------------------------------------------------------------

# Folders that hold the Qt and MinGW DLLs, so the test
# programs can start when ctest runs them.
get_filename_component(QT_PREFIX "${Qt6_DIR}/../../.." ABSOLUTE)
get_filename_component(COMPILER_BIN "${CMAKE_CXX_COMPILER}" DIRECTORY)
set(TEST_PATH_PREPEND
    "PATH=path_list_prepend:${QT_PREFIX}/bin"
    "PATH=path_list_prepend:${COMPILER_BIN}"
)

qt_add_executable(test_event_repository test_event_repository.cpp)
target_link_libraries(test_event_repository PRIVATE
    dayplanner_core
    Qt6::Test
)

add_test(NAME event_repository COMMAND test_event_repository)
set_tests_properties(event_repository PROPERTIES
    ENVIRONMENT_MODIFICATION "${TEST_PATH_PREPEND}"
)
