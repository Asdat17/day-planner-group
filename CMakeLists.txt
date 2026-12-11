# ------------------------------------------------------------
# Day Planner - CSC 470
# Top-level build file. Builds the desktop app with Qt 6.
# ------------------------------------------------------------
cmake_minimum_required(VERSION 3.21)

project(DayPlanner VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql Test)
qt_standard_project_setup()

# Core library: models and database code with no UI.
# Both the app and the tests link against it.
qt_add_library(dayplanner_core STATIC
    src/models/User.h
    src/models/Event.h
    src/models/Reminder.h
    src/data/DatabaseManager.h
    src/data/DatabaseManager.cpp
    src/data/EventRepository.h
    src/data/EventRepository.cpp
    src/data/UserRepository.h
    src/data/UserRepository.cpp
    src/data/ReminderRepository.h
    src/data/ReminderRepository.cpp
    src/settings/AppSettings.h
    src/settings/AppSettings.cpp
    src/reports/ReportBuilder.h
    src/reports/ReportBuilder.cpp
    src/auth/PasswordHasher.h
    src/auth/PasswordHasher.cpp
    src/auth/AuthService.h
    src/auth/AuthService.cpp
)
target_include_directories(dayplanner_core PUBLIC src)
target_link_libraries(dayplanner_core PUBLIC
    Qt6::Core
    Qt6::Sql
)

# Main application
qt_add_executable(DayPlanner WIN32
    src/main.cpp
    src/MainWindow.h
    src/MainWindow.cpp
    src/ui/LoginDialog.h
    src/ui/LoginDialog.cpp
    src/ui/RegisterDialog.h
    src/ui/RegisterDialog.cpp
    src/ui/ItemDialog.h
    src/ui/ItemDialog.cpp
    src/ui/DayListWidget.h
    src/ui/DayListWidget.cpp
    src/ui/ItemEditor.h
    src/ui/ItemEditor.cpp
    src/ui/WeekViewWidget.h
    src/ui/WeekViewWidget.cpp
    src/ui/ReminderNotifier.h
    src/ui/ReminderNotifier.cpp
    src/ui/ReportsWindow.h
    src/ui/ReportsWindow.cpp
    src/ui/SettingsDialog.h
    src/ui/SettingsDialog.cpp
)

target_link_libraries(DayPlanner PRIVATE
    dayplanner_core
    Qt6::Widgets
)

# Unit tests (only built once the tests folder has its CMakeLists.txt)
enable_testing()
if(EXISTS "${CMAKE_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)
endif()
