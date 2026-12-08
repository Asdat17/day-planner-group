// ------------------------------------------------------------
// AuthService.cpp
// Implementation of account creation and sign in.
// ------------------------------------------------------------
#include "AuthService.h"

#include <QDateTime>

#include "PasswordHasher.h"

AuthService::AuthService(UserRepository &users)
    : m_users(users)
{
}

QString AuthService::registerUser(const QString &username, const QString &password,
                                  const QString &confirmPassword)
{
    if (!isValidUsername(username)) {
        return "Username must be 3-20 characters: letters, numbers, or _.";
    }
    if (password.length() < 8) {
        return "Password must be at least 8 characters.";
    }
    if (password != confirmPassword) {
        return "Passwords do not match.";
    }
    if (m_users.usernameExists(username)) {
        return "That username is already taken.";
    }

    QString salt = PasswordHasher::makeSalt();

    User user;
    user.setUsername(username);
    user.setSalt(salt);
    user.setPasswordHash(PasswordHasher::hashPassword(password, salt));
    user.setCreatedAt(QDateTime::currentDateTime());

    if (!m_users.addUser(user)) {
        return "Could not save the account. Please try again.";
    }
    return "";
}

bool AuthService::login(const QString &username, const QString &password, User &userOut)
{
    // Use the same message for both cases so nobody can tell
    // whether a username exists.
    m_lastError = "Incorrect username or password.";

    User user = m_users.findByUsername(username);
    if (user.id() == -1) {
        return false;
    }

    QString hash = PasswordHasher::hashPassword(password, user.salt());
    if (hash != user.passwordHash()) {
        return false;
    }

    m_lastError = "";
    userOut = user;
    return true;
}

QString AuthService::lastError() const
{
    return m_lastError;
}

bool AuthService::isValidUsername(const QString &username)
{
    if (username.length() < 3 || username.length() > 20) {
        return false;
    }

    for (QChar c : username) {
        bool isAsciiLetter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bool isDigit = (c >= '0' && c <= '9');
        if (!isAsciiLetter && !isDigit && c != '_') {
            return false;
        }
    }
    return true;
}
