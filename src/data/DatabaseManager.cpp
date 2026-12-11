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
{
    m_connectionName = connectionName;
}

DatabaseManager::~DatabaseManager()
{
    close();
}

bool DatabaseManager::open(const QString &path)
{
    // Reuse the connection if it was already created, otherwise
    // Qt warns about a duplicate connection name.
    if (QSqlDatabase::contains(m_connectionName)) {
        m_db = QSqlDatabase::database(m_connectionName, false);
        m_db.close();
    } else {
        m_db = QSqlDatabase::addDatabase("QSQLITE", m_connectionName);
    }

    m_db.setDatabaseName(path);

    if (!m_db.open()) {
        m_lastError = m_db.lastError().text();
        return false;
    }

    return createTables();
}

void DatabaseManager::close()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool DatabaseManager::isOpen() const
{
    return m_db.isOpen();
}

QString DatabaseManager::lastError() const
{
    return m_lastError;
}

QSqlDatabase DatabaseManager::database() const
{
    return m_db;
}

QString DatabaseManager::defaultDatabasePath()
{
    QString folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(folder);
    return folder + "/dayplanner.db";
}

bool DatabaseManager::createTables()
{
    QString usersTable =
        "CREATE TABLE IF NOT EXISTS users ("
        "  id            INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  username      TEXT UNIQUE NOT NULL,"
        "  password_hash TEXT NOT NULL,"
        "  salt          TEXT NOT NULL,"
        "  created_at    TEXT NOT NULL"
        ")";

    QString eventsTable =
        "CREATE TABLE IF NOT EXISTS events ("
        "  id          INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  user_id     INTEGER NOT NULL,"
        "  title       TEXT NOT NULL,"
        "  description TEXT,"
        "  location    TEXT,"
        "  category    TEXT,"
        "  start_time  TEXT NOT NULL,"
        "  end_time    TEXT NOT NULL,"
        "  type        TEXT NOT NULL DEFAULT 'Event',"
        "  priority    INTEGER NOT NULL DEFAULT 1,"
        "  completed   INTEGER NOT NULL DEFAULT 0"
        ")";

    QString remindersTable =
        "CREATE TABLE IF NOT EXISTS reminders ("
        "  id             INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  event_id       INTEGER NOT NULL,"
        "  minutes_before INTEGER NOT NULL,"
        "  dismissed      INTEGER NOT NULL DEFAULT 0"
        ")";

    if (!runQuery(usersTable)) {
        return false;
    }
    if (!runQuery(eventsTable)) {
        return false;
    }
    if (!runQuery(remindersTable)) {
        return false;
    }
    return true;
}

bool DatabaseManager::runQuery(const QString &sql)
{
    QSqlQuery query(m_db);
    if (!query.exec(sql)) {
        m_lastError = query.lastError().text();
        return false;
    }
    return true;
}
