// ------------------------------------------------------------
// test_event_repository.cpp
// Unit tests for EventRepository. Every test gets a fresh
// in-memory database with one test user.
// ------------------------------------------------------------
#include <QSqlQuery>
#include <QtTest>

#include "data/DatabaseManager.h"
#include "data/EventRepository.h"

class TestEventRepository : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void addSetsId();
    void findReturnsSameFields();
    void findMissingEventReturnsEmpty();
    void updateChangesFields();
    void removeDeletesEvent();
    void removeDeletesReminders();
    void eventsForDayFiltersAndSorts();

private:
    int addUser(const QString &username);
    int countReminders(int eventId);
    Event makeEvent(int userId, const QString &title, QDateTime start, QDateTime end);

    DatabaseManager *m_dbManager = nullptr;
    int m_userId = -1;
};

// ---- setup -------------------------------------------------

void TestEventRepository::init()
{
    m_dbManager = new DatabaseManager("test");
    QVERIFY(m_dbManager->open(":memory:"));
    m_userId = addUser("alice");
    QVERIFY(m_userId > 0);
}

void TestEventRepository::cleanup()
{
    delete m_dbManager;
    m_dbManager = nullptr;
}

int TestEventRepository::addUser(const QString &username)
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

int TestEventRepository::countReminders(int eventId)
{
    QSqlQuery query(m_dbManager->database());
    query.prepare("SELECT COUNT(*) FROM reminders WHERE event_id = ?");
    query.addBindValue(eventId);
    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }
    return -1;
}

Event TestEventRepository::makeEvent(int userId, const QString &title,
                                     QDateTime start, QDateTime end)
{
    return Event(-1, userId, title, "Description", "Room 101", "Class", start, end);
}

// ---- tests -------------------------------------------------

void TestEventRepository::addSetsId()
{
    EventRepository repo(m_dbManager->database());
    Event event = makeEvent(m_userId, "Lecture",
                            QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(10, 0)));

    QCOMPARE(event.id(), -1);
    QVERIFY(repo.addEvent(event));
    QVERIFY(event.id() > 0);
}

void TestEventRepository::findReturnsSameFields()
{
    EventRepository repo(m_dbManager->database());
    Event event = makeEvent(m_userId, "Lecture",
                            QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(10, 30)));
    QVERIFY(repo.addEvent(event));

    Event found = repo.findEvent(event.id());
    QCOMPARE(found.id(), event.id());
    QCOMPARE(found.userId(), m_userId);
    QCOMPARE(found.title(), QString("Lecture"));
    QCOMPARE(found.description(), QString("Description"));
    QCOMPARE(found.location(), QString("Room 101"));
    QCOMPARE(found.category(), QString("Class"));
    QCOMPARE(found.start(), event.start());
    QCOMPARE(found.end(), event.end());
}

void TestEventRepository::findMissingEventReturnsEmpty()
{
    EventRepository repo(m_dbManager->database());
    Event found = repo.findEvent(9999);
    QCOMPARE(found.id(), -1);
}

void TestEventRepository::updateChangesFields()
{
    EventRepository repo(m_dbManager->database());
    Event event = makeEvent(m_userId, "Lecture",
                            QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(10, 0)));
    QVERIFY(repo.addEvent(event));

    event.setTitle("Lab");
    event.setLocation("Room 202");
    event.setStart(QDateTime(QDate(2026, 12, 8), QTime(13, 0)));
    event.setEnd(QDateTime(QDate(2026, 12, 8), QTime(15, 0)));
    QVERIFY(repo.updateEvent(event));

    Event found = repo.findEvent(event.id());
    QCOMPARE(found.title(), QString("Lab"));
    QCOMPARE(found.location(), QString("Room 202"));
    QCOMPARE(found.start(), event.start());
    QCOMPARE(found.end(), event.end());
}

void TestEventRepository::removeDeletesEvent()
{
    EventRepository repo(m_dbManager->database());
    Event event = makeEvent(m_userId, "Lecture",
                            QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(10, 0)));
    QVERIFY(repo.addEvent(event));

    QVERIFY(repo.removeEvent(event.id()));
    QCOMPARE(repo.findEvent(event.id()).id(), -1);

    // Removing it a second time should fail because it is gone.
    QVERIFY(!repo.removeEvent(event.id()));
}

void TestEventRepository::removeDeletesReminders()
{
    EventRepository repo(m_dbManager->database());
    Event event = makeEvent(m_userId, "Lecture",
                            QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(10, 0)));
    QVERIFY(repo.addEvent(event));

    QSqlQuery query(m_dbManager->database());
    query.prepare("INSERT INTO reminders (event_id, minutes_before) VALUES (?, 15)");
    query.addBindValue(event.id());
    QVERIFY(query.exec());
    QCOMPARE(countReminders(event.id()), 1);

    QVERIFY(repo.removeEvent(event.id()));
    QCOMPARE(countReminders(event.id()), 0);
}

void TestEventRepository::eventsForDayFiltersAndSorts()
{
    EventRepository repo(m_dbManager->database());
    QDate day(2026, 12, 7);
    int otherUser = addUser("bob");

    // Added out of order on purpose to check the sorting.
    Event late = makeEvent(m_userId, "Late", QDateTime(day, QTime(15, 0)),
                           QDateTime(day, QTime(16, 0)));
    Event early = makeEvent(m_userId, "Early", QDateTime(day, QTime(8, 0)),
                            QDateTime(day, QTime(9, 0)));
    Event nextDay = makeEvent(m_userId, "Next day", QDateTime(day.addDays(1), QTime(0, 0)),
                              QDateTime(day.addDays(1), QTime(1, 0)));
    Event bobsEvent = makeEvent(otherUser, "Bob's event", QDateTime(day, QTime(10, 0)),
                                QDateTime(day, QTime(11, 0)));
    QVERIFY(repo.addEvent(late));
    QVERIFY(repo.addEvent(early));
    QVERIFY(repo.addEvent(nextDay));
    QVERIFY(repo.addEvent(bobsEvent));

    QList<Event> events = repo.eventsForDay(m_userId, day);
    QCOMPARE(events.size(), 2);
    QCOMPARE(events[0].title(), QString("Early"));
    QCOMPARE(events[1].title(), QString("Late"));
}

QTEST_GUILESS_MAIN(TestEventRepository)
#include "test_event_repository.moc"
