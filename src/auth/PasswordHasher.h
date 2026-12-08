// ------------------------------------------------------------
// PasswordHasher.h
// Turns a password into a hash so we never store the real
// password. Each user gets their own random salt, so two
// users with the same password still get different hashes.
// ------------------------------------------------------------
#ifndef PASSWORDHASHER_H
#define PASSWORDHASHER_H

#include <QString>

class PasswordHasher
{
public:
    // 16 random bytes written as hex (32 characters).
    static QString makeSalt();

    // SHA-256 of salt + password, written as hex.
    static QString hashPassword(const QString &password, const QString &salt);
};

#endif // PASSWORDHASHER_H
