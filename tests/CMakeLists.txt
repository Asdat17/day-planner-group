# ------------------------------------------------------------
# Unit tests (Qt Test). Run them from the VS Code Testing
# sidebar or with: ctest --preset debug
# ------------------------------------------------------------

qt_add_executable(test_event_repository test_event_repository.cpp)
target_link_libraries(test_event_repository PRIVATE
    dayplanner_core
    Qt6::Test
)

add_test(NAME event_repository COMMAND test_event_repository)
