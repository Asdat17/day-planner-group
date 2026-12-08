// ------------------------------------------------------------
// PasswordHasher.cpp
// Implementation of password salting and hashing.
// ------------------------------------------------------------
#include "PasswordHasher.h"

#include <QByteArray>
#include <QCryptographicHash>
#include <QRandomGenerator>

QString PasswordHasher::makeSalt()
{
    QByteArray bytes;
    for (int i = 0; i < 16; i++) {
        bytes.append(static_cast<char>(QRandomGenerator::global()->bounded(256)));
    }
    return QString(bytes.toHex());
}

QString PasswordHasher::hashPassword(const QString &password, const QString &salt)
{
    QByteArray data = (salt + password).toUtf8();
    QByteArray hash = QCryptographicHash::hash(data, QCryptographicHash::Sha256);
    return QString(hash.toHex());
}
