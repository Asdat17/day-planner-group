// ------------------------------------------------------------
// test_event.cpp
// Unit tests for the Event class: checking input before
// saving (FR-5) and the overdue rule (FR-10). No database.
// ------------------------------------------------------------
#include <QtTest>

#include "models/Event.h"

class TestEvent : public QObject
{
    Q_OBJECT

private slots:
    void validItemPasses();
    void emptyTitleFails();
    void endBeforeStartFails();
    void overdueOnlyWhenPastAndNotDone();

private:
    Event makeEvent(const QString &title, QDateTime start, QDateTime end);
};

Event TestEvent::makeEvent(const QString &title, QDateTime start, QDateTime end)
{
    Event event;
    event.setTitle(title);
    event.setStart(start);
    event.setEnd(end);
    return event;
}

void TestEvent::validItemPasses()
{
    Event event = makeEvent("Lecture", QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(10, 0)));
    QCOMPARE(event.validate(), QString(""));
}

void TestEvent::emptyTitleFails()
{
    Event event = makeEvent("   ", QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                            QDateTime(QDate(2026, 12, 7), QTime(10, 0)));
    QCOMPARE(event.validate(), QString("Please enter a title."));
}

void TestEvent::endBeforeStartFails()
{
    Event before = makeEvent("Lecture", QDateTime(QDate(2026, 12, 7), QTime(10, 0)),
                             QDateTime(QDate(2026, 12, 7), QTime(9, 0)));
    QCOMPARE(before.validate(), QString("End time must be after the start time."));

    Event same = makeEvent("Lecture", QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                           QDateTime(QDate(2026, 12, 7), QTime(9, 0)));
    QCOMPARE(same.validate(), QString("End time must be after the start time."));
}

void TestEvent::overdueOnlyWhenPastAndNotDone()
{
    QDateTime now(QDate(2026, 12, 7), QTime(12, 0));

    Event past = makeEvent("Past", QDateTime(QDate(2026, 12, 7), QTime(9, 0)),
                           QDateTime(QDate(2026, 12, 7), QTime(10, 0)));
    Event future = makeEvent("Future", QDateTime(QDate(2026, 12, 7), QTime(14, 0)),
                             QDateTime(QDate(2026, 12, 7), QTime(15, 0)));

    QVERIFY(past.isOverdue(now));
    QVERIFY(!future.isOverdue(now));

    past.setCompleted(true);
    QVERIFY(!past.isOverdue(now)); // done items are never overdue
}

QTEST_GUILESS_MAIN(TestEvent)
#include "test_event.moc"
