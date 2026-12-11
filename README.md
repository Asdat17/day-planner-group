# Day Planner

A desktop day planner built for CSC 470. The app is written in C++17 with
Qt 6 for the user interface and SQLite (through Qt SQL) for storing data
locally. Users can sign in, see their schedule on a calendar, add and
edit events, and get reminders before events start.

## Features

- User accounts and sign in (passwords are stored as salted SHA-256 hashes)
- Month calendar with days that have items in bold
- Day list: add, edit, and delete tasks and events, mark them done, and see
  overdue items in red
- Categories for items
- Week view: seven columns, one per day, with each day's items in order
- Reminders: a tray notification and a pop-up when an item's reminder is due
- Reports: totals for a date range (per category, per week, per type, and
  the busiest day), with an option to save them as a CSV file
- Settings: default reminder time and first day of the week, kept between
  runs

## Requirements

- Qt 6.8.3 (MinGW 64-bit), installed at `C:\Qt\6.8.3\mingw_64`
- MinGW 13.1 (comes with Qt, `C:\Qt\Tools\mingw1310_64`)
- CMake 3.21 or newer (comes with Qt, `C:\Qt\Tools\CMake_64`)
- Ninja (comes with Qt, `C:\Qt\Tools\Ninja`)
- VS Code with the C/C++ and CMake Tools extensions

The tool paths are set in `CMakePresets.json` and `.vscode/`. If Qt is
installed somewhere else, update the paths in those files.

## Building and Running

### In VS Code

Building and running use the CMake Tools extension (buttons in the
blue status bar at the bottom of the window).

1. Open the project folder in VS Code. CMake Tools configures it
   automatically using the `debug` preset.
2. Press **F7** (or click **Build**) to build.
3. Press **Shift+F5** (or click the **▷** button) to run the app.
4. Press **Ctrl+F5** (or click the **bug** icon) to run it in the debugger.

### From the command line

```powershell
C:\Qt\Tools\CMake_64\bin\cmake.exe --preset debug
C:\Qt\Tools\CMake_64\bin\cmake.exe --build --preset debug
```

Use `release` instead of `debug` for an optimized build. The program is
written to `build\debug\DayPlanner.exe` (or `build\release\`). To run it
outside VS Code, add `C:\Qt\6.8.3\mingw_64\bin` and
`C:\Qt\Tools\mingw1310_64\bin` to `PATH` first so Windows can find the Qt
DLLs.

The app stores its data in a SQLite file, `dayplanner.db`, in the user's
app data folder (`%APPDATA%\CSC 470\Day Planner\`). It is created on the
first run.

## Signing In

The app opens with a **Sign In** window.

1. The first time, click **Create Account**, pick a username (3-20
   letters, numbers, or `_`) and a password (at least 8 characters),
   then click **Create Account**.
2. Back in the Sign In window, your username is filled in. Type your
   password and click **Sign In**.
3. Use **File > Log Out** to go back to the Sign In window.

Accounts are stored only in your local `dayplanner.db` file.

## Using the Planner

- Click a day on the calendar to see its items on the right, sorted by time.
  **Today** jumps back to the current date.
- **Add** opens a form for a new item: title, type (Task or Event), date,
  start and end time, priority, location, and notes. The title is required
  and the end time must be after the start time.
- **Edit** (or double-click) changes the selected item. **Delete** asks for
  confirmation first.
- Tick the checkbox to mark an item done. Items that are past their end time
  and not done are shown in red with "(Overdue)".
- Days that have items are shown in bold on the calendar.

## Running the Tests

The unit tests use Qt Test and are run by CTest.

- **VS Code:** open the **Testing** view in the left sidebar (flask icon)
  and click **Run Tests**.
- **Command line** (after building):

```powershell
C:\Qt\Tools\CMake_64\bin\ctest.exe --preset debug
```

## Folder Layout

```
csc - dayplanner/
  CMakeLists.txt       Build instructions
  CMakePresets.json    Debug / release build and test settings
  .vscode/             VS Code settings
  src/
    main.cpp           Program entry point
    MainWindow.*       Main window
    models/            Data classes: User, Event, Reminder
    data/              Database code: DatabaseManager, EventRepository,
                       UserRepository, ReminderRepository
    auth/              Sign in and accounts: AuthService, PasswordHasher
    reports/           Report numbers: ReportBuilder
    settings/          Saved preferences: AppSettings
    ui/                Dialogs and widgets: LoginDialog, RegisterDialog,
                       ItemDialog, ItemEditor, DayListWidget, WeekViewWidget,
                       ReminderNotifier, ReportsWindow, SettingsDialog
  tests/               Unit tests (Qt Test)
  docs/                Project documents
```

## Team

- Ahmed
- Michael
- Nathan
