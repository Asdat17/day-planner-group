// ------------------------------------------------------------
// AuthService.h
// Creating accounts and signing in. Checks the input, hashes
// passwords, and uses UserRepository to read and save users.
// ------------------------------------------------------------
#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include <QString>

#include "data/UserRepository.h"
#include "models/User.h"

class AuthService
{
public:
    explicit AuthService(UserRepository &users);

    // Creates a new account. Returns an empty string on success,
    // or a message explaining what is wrong.
    QString registerUser(const QString &username, const QString &password,
                         const QString &confirmPassword);

    // Checks the username and password. On success, fills in
    // userOut and returns true. On failure, see lastError().
    bool login(const QString &username, const QString &password, User &userOut);

    QString lastError() const;

private:
    bool isValidUsername(const QString &username);

    UserRepository &m_users;
    QString m_lastError;
};

#endif // AUTHSERVICE_H
