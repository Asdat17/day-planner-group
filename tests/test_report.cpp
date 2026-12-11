// ------------------------------------------------------------
// test_report.cpp
// Unit tests for ReportBuilder: totals, busiest day, weeks
// and the CSV text. No database needed.
// ------------------------------------------------------------
#include <QtTest>

#include "reports/ReportBuilder.h"

class TestReport : public QObject
{
    Q_OBJECT

private slots:
    void emptyListGivesZeros();
    void countsTotalAndDone();
    void countsByCategory();
    void blankCategoryCountsAsNone();
    void countsByType();
    void busiestDayPicksMostItems();
    void busiestDayTiePicksEarliest();
    void weekStartMondayAndSunday();
    void countsByWeek();
    void csvHasHeaderAndTotals();
    void csvQuotesCommas();

private:
    Event makeEvent(const QDate &day, const QString &category, const QString &type,
                    bool done);
};

Event TestReport::makeEvent(const QDate &day, const QString &category,
                            const QString &type, bool done)
{
    Event event(-1, 1, "Item", "", "", category,
                QDateTime(day, QTime(9, 0)), QDateTime(day, QTime(10, 0)));
    event.setType(type);
    event.setCompleted(done);
    return event;
}

void TestReport::emptyListGivesZeros()
{
    ReportBuilder report({}, Qt::Monday);
    QCOMPARE(report.totalCount(), 0);
    QCOMPARE(report.completedCount(), 0);
    QVERIFY(!report.busiestDay().isValid());
    QVERIFY(report.countByCategory().isEmpty());
}

void TestReport::countsTotalAndDone()
{
    QList<Event> events;
    events.append(makeEvent(QDate(2026, 12, 7), "School", "Task", true));
    events.append(makeEvent(QDate(2026, 12, 7), "School", "Task", false));
    events.append(makeEvent(QDate(2026, 12, 8), "Work", "Event", true));

    ReportBuilder report(events, Qt::Monday);
    QCOMPARE(report.totalCount(), 3);
    QCOMPARE(report.completedCount(), 2);
}

void TestReport::countsByCategory()
{
    QList<Event> events;
    events.append(makeEvent(QDate(2026, 12, 7), "School", "Task", false));
    events.append(makeEvent(QDate(2026, 12, 8), "School", "Task", false));
    events.append(makeEvent(QDate(2026, 12, 9), "Work", "Event", false));

    QMap<QString, int> counts = ReportBuilder(events, Qt::Monday).countByCategory();
    QCOMPARE(counts.size(), 2);
    QCOMPARE(counts["School"], 2);
    QCOMPARE(counts["Work"], 1);
}

void TestReport::blankCategoryCountsAsNone()
{
    QList<Event> events;
    events.append(makeEvent(QDate(2026, 12, 7), "", "Task", false));

    QMap<QString, int> counts = ReportBuilder(events, Qt::Monday).countByCategory();
    QCOMPARE(counts["None"], 1);
}

void TestReport::countsByType()
{
    QList<Event> events;
    events.append(makeEvent(QDate(2026, 12, 7), "School", "Task", false));
    events.append(makeEvent(QDate(2026, 12, 7), "School", "Event", false));
    events.append(makeEvent(QDate(2026, 12, 8), "School", "Event", false));

    QMap<QString, int> counts = ReportBuilder(events, Qt::Monday).countByType();
    QCOMPARE(counts["Task"], 1);
    QCOMPARE(counts["Event"], 2);
}

void TestReport::busiestDayPicksMostItems()
{
    QList<Event> events;
    events.append(makeEvent(QDate(2026, 12, 7), "School", "Task", false));
    events.append(makeEvent(QDate(2026, 12, 9), "School", "Task", false));
    events.append(makeEvent(QDate(2026, 12, 9), "Work", "Task", false));

    ReportBuilder report(events, Qt::Monday);
    QCOMPARE(report.busiestDay(), QDate(2026, 12, 9));
    QCOMPARE(report.countOnDay(QDate(2026, 12, 9)), 2);
}

void TestReport::busiestDayTiePicksEarliest()
{
    QList<Event> events;
    events.append(makeEvent(QDate(2026, 12, 10), "School", "Task", false));
    events.append(makeEvent(QDate(2026, 12, 8), "School", "Task", false));

    QCOMPARE(ReportBuilder(events, Qt::Monday).busiestDay(), QDate(2026, 12, 8));
}

void TestReport::weekStartMondayAndSunday()
{
    // Dec 10, 2026 is a Thursday.
    QDate thursday(2026, 12, 10);
    QCOMPARE(ReportBuilder::weekStart(thursday, Qt::Monday), QDate(2026, 12, 7));
    QCOMPARE(ReportBuilder::weekStart(thursday, Qt::Sunday), QDate(2026, 12, 6));

    // A Sunday is the last day of a Monday week but the first of a Sunday week.
    QDate sunday(2026, 12, 13);
    QCOMPARE(ReportBuilder::weekStart(sunday, Qt::Monday), QDate(2026, 12, 7));
    QCOMPARE(ReportBuilder::weekStart(sunday, Qt::Sunday), QDate(2026, 12, 13));
}

void TestReport::countsByWeek()
{
    QList<Event> events;
    events.append(makeEvent(QDate(2026, 12, 7), "School", "Task", false));  // Mon
    events.append(makeEvent(QDate(2026, 12, 13), "School", "Task", false)); // Sun
    events.append(makeEvent(QDate(2026, 12, 14), "School", "Task", false)); // next Mon

    QMap<QDate, int> mondayWeeks = ReportBuilder(events, Qt::Monday).countByWeek();
    QCOMPARE(mondayWeeks[QDate(2026, 12, 7)], 2);
    QCOMPARE(mondayWeeks[QDate(2026, 12, 14)], 1);

    QMap<QDate, int> sundayWeeks = ReportBuilder(events, Qt::Sunday).countByWeek();
    QCOMPARE(sundayWeeks[QDate(2026, 12, 6)], 1);
    QCOMPARE(sundayWeeks[QDate(2026, 12, 13)], 2);
}

void TestReport::csvHasHeaderAndTotals()
{
    QList<Event> events;
    events.append(makeEvent(QDate(2026, 12, 7), "School", "Task", true));
    events.append(makeEvent(QDate(2026, 12, 7), "Work", "Event", false));

    QString csv = ReportBuilder(events, Qt::Monday).toCsv();
    QStringList lines = csv.split('\n');

    QCOMPARE(lines[0], QString("Section,Name,Count"));
    QVERIFY(lines.contains("Summary,Total items,2"));
    QVERIFY(lines.contains("Summary,Done,1"));
    QVERIFY(lines.contains("Summary,Not done,1"));
    QVERIFY(lines.contains("Summary,Busiest day 2026-12-07,2"));
    QVERIFY(lines.contains("Category,School,1"));
    QVERIFY(lines.contains("Type,Event,1"));
    QVERIFY(lines.contains("Week of,2026-12-07,2"));
}

void TestReport::csvQuotesCommas()
{
    QList<Event> events;
    events.append(makeEvent(QDate(2026, 12, 7), "Home, Family", "Task", false));

    QString csv = ReportBuilder(events, Qt::Monday).toCsv();
    QVERIFY(csv.contains("Category,\"Home, Family\",1"));
}

QTEST_MAIN(TestReport)
#include "test_report.moc"
