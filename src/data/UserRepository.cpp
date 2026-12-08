// ------------------------------------------------------------
// UserRepository.cpp
// Implementation of user account storage.
// ------------------------------------------------------------
#include "UserRepository.h"

#include <QSqlQuery>
#include <QVariant>

UserRepository::UserRepository(const QSqlDatabase &db)
{
    m_db = db;
}

bool UserRepository::addUser(User &user)
{
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO users (username, password_hash, salt, created_at) "
                  "VALUES (?, ?, ?, ?)");
    query.addBindValue(user.username());
    query.addBindValue(user.passwordHash());
    query.addBindValue(user.salt());
    query.addBindValue(user.createdAt().toString(Qt::ISODate));

    if (!query.exec()) {
        return false;
    }

    user.setId(query.lastInsertId().toInt());
    return true;
}

User UserRepository::findByUsername(const QString &username)
{
    QSqlQuery query(m_db);
    query.prepare("SELECT id, username, password_hash, salt, created_at "
                  "FROM users WHERE username = ?");
    query.addBindValue(username);

    User user;
    if (query.exec() && query.next()) {
        user.setId(query.value(0).toInt());
        user.setUsername(query.value(1).toString());
        user.setPasswordHash(query.value(2).toString());
        user.setSalt(query.value(3).toString());
        user.setCreatedAt(QDateTime::fromString(query.value(4).toString(), Qt::ISODate));
    }
    return user; // id stays -1 if nothing was found
}

bool UserRepository::usernameExists(const QString &username)
{
    return findByUsername(username).id() != -1;
}
