// ------------------------------------------------------------
// main.cpp
// Entry point for the Day Planner application.
// ------------------------------------------------------------
#include <QApplication>
#include <QMessageBox>

#include "MainWindow.h"
#include "auth/AuthService.h"
#include "data/DatabaseManager.h"
#include "data/EventRepository.h"
#include "data/ReminderRepository.h"
#include "data/UserRepository.h"
#include "ui/LoginDialog.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Day Planner");
    app.setApplicationVersion("0.1.0");
    app.setOrganizationName("CSC 470");

    // Fusion is Qt's built-in flat style. It looks the same on every system.
    app.setStyle("Fusion");

    // One stylesheet for the whole app, so every window looks the same.
    // Labels named "titleLabel" or "errorLabel" get their own look.
    // The black text and white boxes keep it readable in dark mode.
    QString style =
        "QWidget { font-family: Segoe UI; font-size: 10pt; color: black; }"
        "QMainWindow, QDialog, QMenuBar { background: whitesmoke; }"
        "QMenu { background: white; }"
        "QPushButton { background: white; border: 1px solid lightgray;"
        "              border-radius: 5px; padding: 6px 14px; }"
        "QLineEdit, QTextEdit, QListWidget, QComboBox, QDateEdit, QTimeEdit {"
        "    background: white; border: 1px solid lightgray; padding: 3px; }"
        "QCalendarWidget QAbstractItemView { background: white;"
        "    alternate-background-color: gainsboro;"
        "    selection-background-color: steelblue; selection-color: white; }"
        "QCalendarWidget QWidget#qt_calendar_navigationbar { background: steelblue; }"
        "QLabel#titleLabel { font-size: 14pt; font-weight: bold; }"
        "QLabel#errorLabel { color: red; }";
    app.setStyleSheet(style);

    // The sign-in window closes before the main window opens, so we
    // don't want Qt to quit when "the last window" closes. The main
    // window tells the app to quit instead (see MainWindow::closeEvent).
    app.setQuitOnLastWindowClosed(false);

    // Open (or create) the local database before showing anything.
    DatabaseManager database;
    if (!database.open(DatabaseManager::defaultDatabasePath())) {
        QMessageBox::critical(nullptr, "Day Planner",
                              "Could not open the database:\n" + database.lastError());
        return 1;
    }

    UserRepository users(database.database());
    AuthService auth(users);
    EventRepository events(database.database());
    ReminderRepository reminders(database.database());

    // Show the sign-in window, then the main window. If the user
    // picks File > Log Out, go back to the sign-in window.
    while (true) {
        LoginDialog login(auth);
        if (login.exec() != QDialog::Accepted) {
            return 0; // closed the sign-in window
        }

        MainWindow window(login.user(), events, reminders);
        window.show();
        app.exec(); // runs until the main window is closed

        if (!window.loggedOut()) {
            return 0; // closed the main window or chose Exit
        }
    }
}
