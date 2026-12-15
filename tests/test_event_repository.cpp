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
    void typePriorityAndCompletedAreSaved();
    void setCompletedChangesValue();
    void datesWithEventsListsEachDayOnce();
    void datesWithEventsOnlyThatMonthAndUser();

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

void TestEventRepository::typePriorityAndCompletedAreSaved()
{
    EventRepository repo(m_dbManager->database());
    Event event = makeEvent(m_userId, "Homework",
                            QDateTime(QDate(2026, 12, 7), QTime(18, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(19, 0)));
    event.setType("Task");
    event.setPriority(Event::PriorityHigh);
    event.setCompleted(true);
    QVERIFY(repo.addEvent(event));

    Event found = repo.findEvent(event.id());
    QCOMPARE(found.type(), QString("Task"));
    QCOMPARE(found.priority(), Event::PriorityHigh);
    QCOMPARE(found.isCompleted(), true);

    // A new item defaults to an Event with Medium priority, not done.
    Event plain = makeEvent(m_userId, "Meeting",
                            QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(10, 0)));
    QVERIFY(repo.addEvent(plain));
    found = repo.findEvent(plain.id());
    QCOMPARE(found.type(), QString("Event"));
    QCOMPARE(found.priority(), Event::PriorityMedium);
    QCOMPARE(found.isCompleted(), false);
}

void TestEventRepository::setCompletedChangesValue()
{
    EventRepository repo(m_dbManager->database());
    Event event = makeEvent(m_userId, "Homework",
                            QDateTime(QDate(2026, 12, 7), QTime(18, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(19, 0)));
    QVERIFY(repo.addEvent(event));

    QVERIFY(repo.setCompleted(event.id(), true));
    QCOMPARE(repo.findEvent(event.id()).isCompleted(), true);

    QVERIFY(repo.setCompleted(event.id(), false));
    QCOMPARE(repo.findEvent(event.id()).isCompleted(), false);

    QVERIFY(!repo.setCompleted(9999, true)); // no such item
}

void TestEventRepository::datesWithEventsListsEachDayOnce()
{
    EventRepository repo(m_dbManager->database());

    // Two items on the 7th, one on the 20th.
    Event a = makeEvent(m_userId, "A", QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                        QDateTime(QDate(2026, 12, 7), QTime(10, 0)));
    Event b = makeEvent(m_userId, "B", QDateTime(QDate(2026, 12, 7), QTime(14, 0)),
                        QDateTime(QDate(2026, 12, 7), QTime(15, 0)));
    Event c = makeEvent(m_userId, "C", QDateTime(QDate(2026, 12, 20), QTime(9, 0)),
                        QDateTime(QDate(2026, 12, 20), QTime(10, 0)));
    QVERIFY(repo.addEvent(a));
    QVERIFY(repo.addEvent(b));
    QVERIFY(repo.addEvent(c));

    QList<QDate> dates = repo.datesWithEvents(m_userId, 2026, 12);
    QCOMPARE(dates.size(), 2);
    QVERIFY(dates.contains(QDate(2026, 12, 7)));
    QVERIFY(dates.contains(QDate(2026, 12, 20)));
}

void TestEventRepository::datesWithEventsOnlyThatMonthAndUser()
{
    EventRepository repo(m_dbManager->database());
    int otherUser = addUser("bob");

    // First and last day of December count; November and January don't.
    Event first = makeEvent(m_userId, "First", QDateTime(QDate(2026, 12, 1), QTime(0, 0)),
                            QDateTime(QDate(2026, 12, 1), QTime(1, 0)));
    Event last = makeEvent(m_userId, "Last", QDateTime(QDate(2026, 12, 31), QTime(23, 0)),
                           QDateTime(QDate(2026, 12, 31), QTime(23, 30)));
    Event november = makeEvent(m_userId, "Nov", QDateTime(QDate(2026, 11, 30), QTime(23, 0)),
                               QDateTime(QDate(2026, 11, 30), QTime(23, 30)));
    Event january = makeEvent(m_userId, "Jan", QDateTime(QDate(2027, 1, 1), QTime(0, 0)),
                              QDateTime(QDate(2027, 1, 1), QTime(1, 0)));
    Event bobs = makeEvent(otherUser, "Bob", QDateTime(QDate(2026, 12, 15), QTime(9, 0)),
                           QDateTime(QDate(2026, 12, 15), QTime(10, 0)));
    QVERIFY(repo.addEvent(first));
    QVERIFY(repo.addEvent(last));
    QVERIFY(repo.addEvent(november));
    QVERIFY(repo.addEvent(january));
    QVERIFY(repo.addEvent(bobs));

    QList<QDate> dates = repo.datesWithEvents(m_userId, 2026, 12);
    QCOMPARE(dates.size(), 2);
    QVERIFY(dates.contains(QDate(2026, 12, 1)));
    QVERIFY(dates.contains(QDate(2026, 12, 31)));
}

QTEST_GUILESS_MAIN(TestEventRepository)
#include "test_event_repository.moc"
