// ------------------------------------------------------------
// test_reminder.cpp
// Unit tests for reminder timing (Reminder::isDue) and for
// ReminderRepository. Every test gets a fresh in-memory
// database with one test user and one event.
// ------------------------------------------------------------
#include <QSqlQuery>
#include <QtTest>

#include "data/DatabaseManager.h"
#include "data/EventRepository.h"
#include "data/ReminderRepository.h"

class TestReminder : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    // Timing rule, no database.
    void notDueBeforeRemindTime();
    void dueAtRemindTime();
    void dueWhileEventIsGoing();
    void notDueAfterEventEnds();
    void notDueWhenDismissed();

    // Saving and loading.
    void noReminderReturnsEmpty();
    void setReminderSavesMinutes();
    void setReminderReplacesOldOne();
    void removeReminderDeletesIt();
    void dismissHidesFromActiveList();
    void activeRemindersOnlyForThatUser();
    void deletingEventDeletesReminder();

private:
    int addUser(const QString &username);
    int addEvent(int userId);

    DatabaseManager *m_dbManager = nullptr;
    int m_userId = -1;
    int m_eventId = -1;

    // Event used by the timing tests: Dec 7, 9:00 to 10:00.
    QDateTime m_start = QDateTime(QDate(2026, 12, 7), QTime(9, 0));
    QDateTime m_end = QDateTime(QDate(2026, 12, 7), QTime(10, 0));
};

// ---- setup -------------------------------------------------

void TestReminder::init()
{
    m_dbManager = new DatabaseManager("test");
    QVERIFY(m_dbManager->open(":memory:"));
    m_userId = addUser("alice");
    QVERIFY(m_userId > 0);
    m_eventId = addEvent(m_userId);
    QVERIFY(m_eventId > 0);
}

void TestReminder::cleanup()
{
    delete m_dbManager;
    m_dbManager = nullptr;
}

int TestReminder::addUser(const QString &username)
{
    QSqlQuery query(m_dbManager->database());
    query.prepare("INSERT INTO users (username, password_hash, salt, created_at) "
                  "VALUES (?, 'hash', 'salt', '2026-12-07T00:00:00')");
    query.addBindValue(username);
    if (!query.exec()) {
        return -1;
    }
    return query.lastInsertId().toInt();
}

int TestReminder::addEvent(int userId)
{
    EventRepository events(m_dbManager->database());
    Event event(-1, userId, "Lecture", "", "", "School", m_start, m_end);
    if (!events.addEvent(event)) {
        return -1;
    }
    return event.id();
}

// ---- timing ------------------------------------------------

void TestReminder::notDueBeforeRemindTime()
{
    Reminder reminder(1, 1, 15, false);
    QDateTime now(QDate(2026, 12, 7), QTime(8, 44)); // 16 minutes before
    QVERIFY(!reminder.isDue(m_start, m_end, now));
}

void TestReminder::dueAtRemindTime()
{
    Reminder reminder(1, 1, 15, false);
    QDateTime now(QDate(2026, 12, 7), QTime(8, 45)); // exactly 15 minutes before
    QVERIFY(reminder.isDue(m_start, m_end, now));
}

void TestReminder::dueWhileEventIsGoing()
{
    // Missed while the app was closed, but the event hasn't ended.
    Reminder reminder(1, 1, 15, false);
    QDateTime now(QDate(2026, 12, 7), QTime(9, 30));
    QVERIFY(reminder.isDue(m_start, m_end, now));
}

void TestReminder::notDueAfterEventEnds()
{
    Reminder reminder(1, 1, 15, false);
    QDateTime now(QDate(2026, 12, 7), QTime(10, 0));
    QVERIFY(!reminder.isDue(m_start, m_end, now));
}

void TestReminder::notDueWhenDismissed()
{
    Reminder reminder(1, 1, 15, true);
    QDateTime now(QDate(2026, 12, 7), QTime(8, 50));
    QVERIFY(!reminder.isDue(m_start, m_end, now));
}

// ---- repository --------------------------------------------

void TestReminder::noReminderReturnsEmpty()
{
    ReminderRepository repo(m_dbManager->database());
    QCOMPARE(repo.reminderForEvent(m_eventId).id(), -1);
}

void TestReminder::setReminderSavesMinutes()
{
    ReminderRepository repo(m_dbManager->database());
    QVERIFY(repo.setReminder(m_eventId, 30));

    Reminder found = repo.reminderForEvent(m_eventId);
    QVERIFY(found.id() > 0);
    QCOMPARE(found.eventId(), m_eventId);
    QCOMPARE(found.minutesBefore(), 30);
    QVERIFY(!found.isDismissed());
}

void TestReminder::setReminderReplacesOldOne()
{
    ReminderRepository repo(m_dbManager->database());
    QVERIFY(repo.setReminder(m_eventId, 30));
    QVERIFY(repo.setReminder(m_eventId, 5));

    // Still only one reminder, with the new time.
    QCOMPARE(repo.activeReminders(m_userId).size(), 1);
    QCOMPARE(repo.reminderForEvent(m_eventId).minutesBefore(), 5);
}

void TestReminder::removeReminderDeletesIt()
{
    ReminderRepository repo(m_dbManager->database());
    QVERIFY(repo.setReminder(m_eventId, 30));
    QVERIFY(repo.removeReminder(m_eventId));
    QCOMPARE(repo.reminderForEvent(m_eventId).id(), -1);
}

void TestReminder::dismissHidesFromActiveList()
{
    ReminderRepository repo(m_dbManager->database());
    QVERIFY(repo.setReminder(m_eventId, 30));
    QCOMPARE(repo.activeReminders(m_userId).size(), 1);

    QVERIFY(repo.dismiss(repo.reminderForEvent(m_eventId).id()));
    QCOMPARE(repo.activeReminders(m_userId).size(), 0);
    QVERIFY(repo.reminderForEvent(m_eventId).isDismissed());
}

void TestReminder::activeRemindersOnlyForThatUser()
{
    int bobId = addUser("bob");
    int bobEventId = addEvent(bobId);

    ReminderRepository repo(m_dbManager->database());
    QVERIFY(repo.setReminder(m_eventId, 30));
    QVERIFY(repo.setReminder(bobEventId, 10));

    QList<Reminder> aliceReminders = repo.activeReminders(m_userId);
    QCOMPARE(aliceReminders.size(), 1);
    QCOMPARE(aliceReminders[0].eventId(), m_eventId);
}

void TestReminder::deletingEventDeletesReminder()
{
    ReminderRepository repo(m_dbManager->database());
    EventRepository events(m_dbManager->database());
    QVERIFY(repo.setReminder(m_eventId, 30));

    QVERIFY(events.removeEvent(m_eventId));
    QCOMPARE(repo.reminderForEvent(m_eventId).id(), -1);
}

QTEST_MAIN(TestReminder)
#include "test_reminder.moc"
