// ------------------------------------------------------------
// test_auth_service.cpp
// Unit tests for creating accounts and signing in. Every test
// gets a fresh in-memory database.
// ------------------------------------------------------------
#include <QtTest>

#include "auth/AuthService.h"
#include "data/DatabaseManager.h"
#include "data/UserRepository.h"

class TestAuthService : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void registerCreatesUser();
    void registerBlocksDuplicateUsername();
    void registerBlocksBadUsername();
    void registerBlocksShortPassword();
    void registerBlocksMismatchedConfirm();
    void loginWithCorrectPassword();
    void loginWithWrongPasswordFails();
    void loginWithUnknownUserFails();
    void passwordIsNotStoredInPlainText();

private:
    DatabaseManager *m_dbManager = nullptr;
    UserRepository *m_users = nullptr;
    AuthService *m_auth = nullptr;
};

// ---- setup -------------------------------------------------

void TestAuthService::init()
{
    m_dbManager = new DatabaseManager("test");
    QVERIFY(m_dbManager->open(":memory:"));
    m_users = new UserRepository(m_dbManager->database());
    m_auth = new AuthService(*m_users);
}

void TestAuthService::cleanup()
{
    delete m_auth;
    delete m_users;
    delete m_dbManager;
    m_auth = nullptr;
    m_users = nullptr;
    m_dbManager = nullptr;
}

// ---- tests -------------------------------------------------

void TestAuthService::registerCreatesUser()
{
    QCOMPARE(m_auth->registerUser("alice", "password123", "password123"), QString(""));
    QVERIFY(m_users->usernameExists("alice"));
}

void TestAuthService::registerBlocksDuplicateUsername()
{
    QCOMPARE(m_auth->registerUser("alice", "password123", "password123"), QString(""));

    QString error = m_auth->registerUser("alice", "different99", "different99");
    QCOMPARE(error, QString("That username is already taken."));
}

void TestAuthService::registerBlocksBadUsername()
{
    QVERIFY(!m_auth->registerUser("al", "password123", "password123").isEmpty());
    QVERIFY(!m_auth->registerUser("alice smith", "password123", "password123").isEmpty());
    QVERIFY(!m_auth->registerUser("abcdefghijklmnopqrstu", "password123", "password123").isEmpty());
    QVERIFY(!m_users->usernameExists("al"));
}

void TestAuthService::registerBlocksShortPassword()
{
    QString error = m_auth->registerUser("alice", "short", "short");
    QCOMPARE(error, QString("Password must be at least 8 characters."));
    QVERIFY(!m_users->usernameExists("alice"));
}

void TestAuthService::registerBlocksMismatchedConfirm()
{
    QString error = m_auth->registerUser("alice", "password123", "password124");
    QCOMPARE(error, QString("Passwords do not match."));
    QVERIFY(!m_users->usernameExists("alice"));
}

void TestAuthService::loginWithCorrectPassword()
{
    QCOMPARE(m_auth->registerUser("alice", "password123", "password123"), QString(""));

    User user;
    QVERIFY(m_auth->login("alice", "password123", user));
    QVERIFY(user.id() > 0);
    QCOMPARE(user.username(), QString("alice"));
}

void TestAuthService::loginWithWrongPasswordFails()
{
    QCOMPARE(m_auth->registerUser("alice", "password123", "password123"), QString(""));

    User user;
    QVERIFY(!m_auth->login("alice", "wrongpassword", user));
    QCOMPARE(m_auth->lastError(), QString("Incorrect username or password."));
    QCOMPARE(user.id(), -1);
}

void TestAuthService::loginWithUnknownUserFails()
{
    User user;
    QVERIFY(!m_auth->login("nobody", "password123", user));
    QCOMPARE(m_auth->lastError(), QString("Incorrect username or password."));
}

void TestAuthService::passwordIsNotStoredInPlainText()
{
    QCOMPARE(m_auth->registerUser("alice", "password123", "password123"), QString(""));
    QCOMPARE(m_auth->registerUser("bob", "password123", "password123"), QString(""));

    User alice = m_users->findByUsername("alice");
    User bob = m_users->findByUsername("bob");

    QVERIFY(!alice.salt().isEmpty());
    QVERIFY(alice.passwordHash() != "password123");

    // Same password, different salt, so the hashes should differ.
    QVERIFY(alice.passwordHash() != bob.passwordHash());
}

QTEST_GUILESS_MAIN(TestAuthService)
#include "test_auth_service.moc"
