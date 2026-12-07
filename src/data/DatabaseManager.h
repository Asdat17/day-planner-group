// ------------------------------------------------------------
// DatabaseManager.h
// Opens the SQLite database and creates the tables the app
// needs. Each DatabaseManager uses its own named connection,
// so tests can open separate in-memory databases.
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
    QString lastError() const { return m_lastError; }
    QSqlDatabase database() const;

    // <AppData>/dayplanner.db. Creates the folder if it is missing.
    static QString defaultDatabasePath();

private:
    bool createTables();
    bool exec(const QString &sql);

    QString m_connectionName;
    QString m_lastError;
};

#endif // DATABASEMANAGER_H
