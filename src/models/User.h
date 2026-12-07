// ------------------------------------------------------------
// User.h
// A registered user of the planner. An id of -1 means the
// user has not been saved to the database yet.
// ------------------------------------------------------------
#ifndef USER_H
#define USER_H

#include <QDateTime>
#include <QString>

class User
{
public:
    User() = default;
    User(int id, const QString &username, const QString &passwordHash,
         const QString &salt, const QDateTime &createdAt)
        : m_id(id), m_username(username), m_passwordHash(passwordHash),
          m_salt(salt), m_createdAt(createdAt)
    {
    }

    int id() const { return m_id; }
    void setId(int id) { m_id = id; }

    QString username() const { return m_username; }
    void setUsername(const QString &username) { m_username = username; }

    QString passwordHash() const { return m_passwordHash; }
    void setPasswordHash(const QString &hash) { m_passwordHash = hash; }

    QString salt() const { return m_salt; }
    void setSalt(const QString &salt) { m_salt = salt; }

    QDateTime createdAt() const { return m_createdAt; }
    void setCreatedAt(const QDateTime &createdAt) { m_createdAt = createdAt; }

private:
    int m_id = -1;
    QString m_username;
    QString m_passwordHash;
    QString m_salt;
    QDateTime m_createdAt;
};

#endif // USER_H
