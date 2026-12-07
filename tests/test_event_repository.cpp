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
    void updateChangesFields();
    void removeDeletesEvent();
    void eventsForDayFiltersAndSorts();
    void deletingUserDeletesEvents();

private:
    int insertUser(const QString &username);
    Event makeEvent(int userId, const QString &title,
                    const QDateTime &start, const QDateTime &end) const;

    DatabaseManager *m_dbManager = nullptr;
    int m_userId = -1;
};

// ---- setup -------------------------------------------------

void TestEventRepository::init()
{
    m_dbManager = new DatabaseManager("test");
    QVERIFY2(m_dbManager->open(":memory:"), qPrintable(m_dbManager->lastError()));
    m_userId = insertUser("alice");
    QVERIFY(m_userId > 0);
}

void TestEventRepository::cleanup()
{
    delete m_dbManager;
    m_dbManager = nullptr;
}

int TestEventRepository::insertUser(const QString &username)
{
    QSqlQuery query(m_dbManager->database());
    query.prepare("INSERT INTO users (username, password_hash, salt, created_at) "
                  "VALUES (?, ?, ?, ?)");
    query.addBindValue(username);
    query.addBindValue("hash");
    query.addBindValue("salt");
    query.addBindValue(QDateTime::currentDateTime().toString(Qt::ISODate));

    if (!query.exec()) {
        return -1;
    }
    return query.lastInsertId().toInt();
}

Event TestEventRepository::makeEvent(int userId, const QString &title,
                                     const QDateTime &start, const QDateTime &end) const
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

    std::optional<Event> found = repo.findEvent(event.id());
    QVERIFY(found.has_value());
    QCOMPARE(found->id(), event.id());
    QCOMPARE(found->userId(), m_userId);
    QCOMPARE(found->title(), QString("Lecture"));
    QCOMPARE(found->description(), QString("Description"));
    QCOMPARE(found->location(), QString("Room 101"));
    QCOMPARE(found->category(), QString("Class"));
    QCOMPARE(found->start(), event.start());
    QCOMPARE(found->end(), event.end());

    QVERIFY(!repo.findEvent(9999).has_value());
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

    std::optional<Event> found = repo.findEvent(event.id());
    QVERIFY(found.has_value());
    QCOMPARE(found->title(), QString("Lab"));
    QCOMPARE(found->location(), QString("Room 202"));
    QCOMPARE(found->start(), event.start());
    QCOMPARE(found->end(), event.end());
}

void TestEventRepository::removeDeletesEvent()
{
    EventRepository repo(m_dbManager->database());
    Event event = makeEvent(m_userId, "Lecture",
                            QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(10, 0)));
    QVERIFY(repo.addEvent(event));

    QVERIFY(repo.removeEvent(event.id()));
    QVERIFY(!repo.findEvent(event.id()).has_value());
    QVERIFY(!repo.removeEvent(event.id())); // already gone
}

void TestEventRepository::eventsForDayFiltersAndSorts()
{
    EventRepository repo(m_dbManager->database());
    const QDate day(2026, 12, 7);
    const int otherUser = insertUser("bob");

    // Added out of order on purpose.
    Event late = makeEvent(m_userId, "Late", QDateTime(day, QTime(15, 0)),
                           QDateTime(day, QTime(16, 0)));
    Event early = makeEvent(m_userId, "Early", QDateTime(day, QTime(8, 0)),
                            QDateTime(day, QTime(9, 0)));
    Event nextDay = makeEvent(m_userId, "Next day", QDateTime(day.addDays(1), QTime(0, 0)),
                              QDateTime(day.addDays(1), QTime(1, 0)));
    Event otherUsers = makeEvent(otherUser, "Bob's event", QDateTime(day, QTime(10, 0)),
                                 QDateTime(day, QTime(11, 0)));
    QVERIFY(repo.addEvent(late));
    QVERIFY(repo.addEvent(early));
    QVERIFY(repo.addEvent(nextDay));
    QVERIFY(repo.addEvent(otherUsers));

    QList<Event> events = repo.eventsForDay(m_userId, day);
    QCOMPARE(events.size(), 2);
    QCOMPARE(events.at(0).title(), QString("Early"));
    QCOMPARE(events.at(1).title(), QString("Late"));
}

void TestEventRepository::deletingUserDeletesEvents()
{
    EventRepository repo(m_dbManager->database());
    Event event = makeEvent(m_userId, "Lecture",
                            QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(10, 0)));
    QVERIFY(repo.addEvent(event));

    QSqlQuery query(m_dbManager->database());
    query.prepare("DELETE FROM users WHERE id = ?");
    query.addBindValue(m_userId);
    QVERIFY(query.exec());

    // Only passes if foreign keys are switched on.
    QVERIFY(!repo.findEvent(event.id()).has_value());
}

QTEST_GUILESS_MAIN(TestEventRepository)
#include "test_event_repository.moc"
