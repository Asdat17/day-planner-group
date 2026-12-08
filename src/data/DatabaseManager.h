// ------------------------------------------------------------
// DatabaseManager.h
// Opens the SQLite database and creates the tables the app
// needs. The connection name lets the tests use their own
// database without touching the app's.
// ------------------------------------------------------------
#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
    explicit DatabaseManager(const QString &connectionName = "dayplanner");
    ~DatabaseManager();

    // Opens (or creates) the database file. Use ":memory:" for a
    // temporary database. Returns false and sets lastError() on failure.
    bool open(const QString &path);
    void close();

    bool isOpen() const;
    QString lastError() const;
    QSqlDatabase database() const;

    // Returns <AppData>/dayplanner.db and creates the folder if needed.
    static QString defaultDatabasePath();

private:
    bool createTables();
    bool runQuery(const QString &sql);

    QString m_connectionName;
    QSqlDatabase m_db;
    QString m_lastError;
};

#endif // DATABASEMANAGER_H
