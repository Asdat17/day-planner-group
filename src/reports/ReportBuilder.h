// ------------------------------------------------------------
// ReportBuilder.h
// Works out the numbers for the Reports window from a list
// of items. Has no UI, so it can be unit tested.
// ------------------------------------------------------------
#ifndef REPORTBUILDER_H
#define REPORTBUILDER_H

#include <QDate>
#include <QList>
#include <QMap>
#include <QString>

#include "models/Event.h"

class ReportBuilder
{
public:
    // firstDayOfWeek is Qt::Monday or Qt::Sunday, used to group
    // items by week.
    ReportBuilder(const QList<Event> &events, int firstDayOfWeek);

    int totalCount() const;
    int completedCount() const;

    // Items per category. A blank category counts as "None".
    QMap<QString, int> countByCategory() const;

    // Items per type ("Task" or "Event").
    QMap<QString, int> countByType() const;

    // Items per week. The key is the first day of that week.
    QMap<QDate, int> countByWeek() const;

    // The day with the most items, or an invalid QDate if there
    // are no items. On a tie, the earliest day wins.
    QDate busiestDay() const;
    int countOnDay(const QDate &day) const;

    // The whole report as CSV text, ready to save to a file.
    QString toCsv() const;

    // The first day of the week that the date falls in. Static, so
    // the week view and Reports window can use it too.
    static QDate weekStart(const QDate &date, int firstDayOfWeek);

private:
    QString csvField(const QString &text) const;

    QList<Event> m_events;
    int m_firstDayOfWeek;
};

#endif // REPORTBUILDER_H
