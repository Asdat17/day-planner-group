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

qt_add_executable(test_auth_service test_auth_service.cpp)
target_link_libraries(test_auth_service PRIVATE
    dayplanner_core
    Qt6::Test
)
add_test(NAME auth_service COMMAND test_auth_service)

qt_add_executable(test_event test_event.cpp)
target_link_libraries(test_event PRIVATE
    dayplanner_core
    Qt6::Test
)
add_test(NAME event COMMAND test_event)

qt_add_executable(test_reminder test_reminder.cpp)
target_link_libraries(test_reminder PRIVATE
    dayplanner_core
    Qt6::Test
)
add_test(NAME reminder COMMAND test_reminder)

qt_add_executable(test_report test_report.cpp)
target_link_libraries(test_report PRIVATE
    dayplanner_core
    Qt6::Test
)
add_test(NAME report COMMAND test_report)
