// ------------------------------------------------------------
// UserRepository.h
// Saves and loads user accounts in the database.
// All queries use prepared statements with bound values.
// ------------------------------------------------------------
#ifndef USERREPOSITORY_H
#define USERREPOSITORY_H

#include <QSqlDatabase>
#include <QString>

#include "models/User.h"

class UserRepository
{
public:
    explicit UserRepository(const QSqlDatabase &db);

    // Inserts the user and stores the new id in user.
    bool addUser(User &user);

    // Returns the user, or a User with id -1 if not found.
    User findByUsername(const QString &username);

    bool usernameExists(const QString &username);

private:
    QSqlDatabase m_db;
};

#endif // USERREPOSITORY_H
