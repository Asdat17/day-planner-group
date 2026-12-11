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
