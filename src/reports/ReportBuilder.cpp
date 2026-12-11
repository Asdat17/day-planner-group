// ------------------------------------------------------------
// ReportBuilder.cpp
// Implementation of the report totals and CSV export.
// ------------------------------------------------------------
#include "ReportBuilder.h"

ReportBuilder::ReportBuilder(const QList<Event> &events, int firstDayOfWeek)
{
    m_events = events;
    m_firstDayOfWeek = firstDayOfWeek;
}

int ReportBuilder::totalCount() const
{
    return m_events.size();
}

int ReportBuilder::completedCount() const
{
    int count = 0;
    for (const Event &event : m_events) {
        if (event.isCompleted()) {
            count++;
        }
    }
    return count;
}

QMap<QString, int> ReportBuilder::countByCategory() const
{
    QMap<QString, int> counts;
    for (const Event &event : m_events) {
        QString category = event.category();
        if (category.isEmpty()) {
            category = "None";
        }
        counts[category]++;
    }
    return counts;
}

QMap<QString, int> ReportBuilder::countByType() const
{
    QMap<QString, int> counts;
    for (const Event &event : m_events) {
        counts[event.type()]++;
    }
    return counts;
}

QMap<QDate, int> ReportBuilder::countByWeek() const
{
    QMap<QDate, int> counts;
    for (const Event &event : m_events) {
        counts[weekStart(event.start().date(), m_firstDayOfWeek)]++;
    }
    return counts;
}

QDate ReportBuilder::busiestDay() const
{
    QMap<QDate, int> perDay;
    for (const Event &event : m_events) {
        perDay[event.start().date()]++;
    }

    // QMap keeps dates in order, so the first day with the highest
    // count is the earliest one.
    QDate busiest;
    int most = 0;
    for (auto it = perDay.begin(); it != perDay.end(); ++it) {
        if (it.value() > most) {
            most = it.value();
            busiest = it.key();
        }
    }
    return busiest;
}

int ReportBuilder::countOnDay(const QDate &day) const
{
    int count = 0;
    for (const Event &event : m_events) {
        if (event.start().date() == day) {
            count++;
        }
    }
    return count;
}

QDate ReportBuilder::weekStart(const QDate &date, int firstDayOfWeek)
{
    // dayOfWeek() is 1 for Monday up to 7 for Sunday.
    int daysBack = (date.dayOfWeek() - firstDayOfWeek + 7) % 7;
    return date.addDays(-daysBack);
}

QString ReportBuilder::toCsv() const
{
    QString csv = "Section,Name,Count\n";

    csv += "Summary,Total items," + QString::number(totalCount()) + "\n";
    csv += "Summary,Done," + QString::number(completedCount()) + "\n";
    csv += "Summary,Not done," + QString::number(totalCount() - completedCount()) + "\n";

    QDate busiest = busiestDay();
    if (busiest.isValid()) {
        csv += "Summary,Busiest day " + busiest.toString(Qt::ISODate) + ","
               + QString::number(countOnDay(busiest)) + "\n";
    }

    QMap<QString, int> categories = countByCategory();
    for (auto it = categories.begin(); it != categories.end(); ++it) {
        csv += "Category," + csvField(it.key()) + "," + QString::number(it.value()) + "\n";
    }

    QMap<QString, int> types = countByType();
    for (auto it = types.begin(); it != types.end(); ++it) {
        csv += "Type," + csvField(it.key()) + "," + QString::number(it.value()) + "\n";
    }

    QMap<QDate, int> weeks = countByWeek();
    for (auto it = weeks.begin(); it != weeks.end(); ++it) {
        csv += "Week of," + it.key().toString(Qt::ISODate) + ","
               + QString::number(it.value()) + "\n";
    }

    return csv;
}

QString ReportBuilder::csvField(const QString &text) const
{
    // A comma, quote or line break would split the field, so wrap
    // it in quotes and double any quotes inside it.
    if (text.contains(',') || text.contains('"') || text.contains('\n')) {
        QString escaped = text;
        escaped.replace("\"", "\"\"");
        return "\"" + escaped + "\"";
    }
    return text;
}
