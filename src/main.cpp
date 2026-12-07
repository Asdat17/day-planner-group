// ------------------------------------------------------------
// main.cpp
// Entry point for the Day Planner application.
// ------------------------------------------------------------
#include <QApplication>
#include <QMessageBox>

#include "MainWindow.h"
#include "data/DatabaseManager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Day Planner");
    app.setApplicationVersion("0.1.0");
    app.setOrganizationName("CSC 470");

    // Open (or create) the local database before showing the window.
    DatabaseManager database;
    if (!database.open(DatabaseManager::defaultDatabasePath())) {
        QMessageBox::critical(nullptr, "Day Planner",
                              "Could not open the database:\n" + database.lastError());
        return 1;
    }

    MainWindow window;
    window.show();

    return app.exec();
}
