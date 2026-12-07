// ------------------------------------------------------------
// DatabaseManager.cpp
// Implementation of the database connection and table setup.
// ------------------------------------------------------------
#include "DatabaseManager.h"

#include <QDir>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>

DatabaseManager::DatabaseManager(const QString &connectionName)
    : m_connectionName(connectionName)
{
}

DatabaseManager::~DatabaseManager()
{
    close();
}

bool DatabaseManager::open(const QString &path)
{
    close();

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", m_connectionName);
    db.setDatabaseName(path);

    if (!db.open()) {
        m_lastError = db.lastError().text();
        return false;
    }

    // SQLite leaves foreign keys off unless asked, and we rely on
    // them to delete a user's events when the user is deleted.
    if (!exec("PRAGMA foreign_keys = ON")) {
        return false;
    }

    return createTables();
}

void DatabaseManager::close()
{
    if (!QSqlDatabase::contains(m_connectionName)) {
        return;
    }

    // The QSqlDatabase handle must be released before the
    // connection can be removed, hence the inner scope.
    {
        QSqlDatabase db = QSqlDatabase::database(m_connectionName, false);
        if (db.isOpen()) {
            db.close();
        }
    }
    QSqlDatabase::removeDatabase(m_connectionName);
}

bool DatabaseManager::isOpen() const
{
    return QSqlDatabase::contains(m_connectionName)
           && QSqlDatabase::database(m_connectionName, false).isOpen();
}

QSqlDatabase DatabaseManager::database() const
{
    return QSqlDatabase::database(m_connectionName, false);
}

QString DatabaseManager::defaultDatabasePath()
{
    const QString folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(folder);
    return folder + "/dayplanner.db";
}

bool DatabaseManager::createTables()
{
    const QString usersTable =
        "CREATE TABLE IF NOT EXISTS users ("
        "  id            INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  username      TEXT UNIQUE NOT NULL,"
        "  password_hash TEXT NOT NULL,"
        "  salt          TEXT NOT NULL,"
        "  created_at    TEXT NOT NULL"
        ")";

    const QString eventsTable =
        "CREATE TABLE IF NOT EXISTS events ("
        "  id          INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  user_id     INTEGER NOT NULL REFERENCES users(id) ON DELETE CASCADE,"
        "  title       TEXT NOT NULL,"
        "  description TEXT,"
        "  location    TEXT,"
        "  category    TEXT,"
        "  start_time  TEXT NOT NULL,"
        "  end_time    TEXT NOT NULL"
        ")";

    const QString remindersTable =
        "CREATE TABLE IF NOT EXISTS reminders ("
        "  id             INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  event_id       INTEGER NOT NULL REFERENCES events(id) ON DELETE CASCADE,"
        "  minutes_before INTEGER NOT NULL,"
        "  dismissed      INTEGER NOT NULL DEFAULT 0"
        ")";

    return exec(usersTable) && exec(eventsTable) && exec(remindersTable);
}

bool DatabaseManager::exec(const QString &sql)
{
    QSqlQuery query(database());
    if (!query.exec(sql)) {
        m_lastError = query.lastError().text();
        return false;
    }
    return true;
}
