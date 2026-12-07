// ------------------------------------------------------------
// EventRepository.cpp
// Implementation of event storage. Dates are stored as
// ISO 8601 text ("yyyy-MM-ddTHH:mm:ss"), which sorts correctly
// as plain strings.
// ------------------------------------------------------------
#include "EventRepository.h"

#include <QSqlQuery>
#include <QVariant>

namespace {

const char *const kSelectColumns =
    "SELECT id, user_id, title, description, location, category, start_time, end_time "
    "FROM events ";

QString toText(const QDateTime &dateTime)
{
    return dateTime.toString(Qt::ISODate);
}

QDateTime fromText(const QString &text)
{
    return QDateTime::fromString(text, Qt::ISODate);
}

} // namespace

EventRepository::EventRepository(const QSqlDatabase &db)
    : m_db(db)
{
}

bool EventRepository::addEvent(Event &event)
{
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO events "
                  "(user_id, title, description, location, category, start_time, end_time) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?)");
    query.addBindValue(event.userId());
    query.addBindValue(event.title());
    query.addBindValue(event.description());
    query.addBindValue(event.location());
    query.addBindValue(event.category());
    query.addBindValue(toText(event.start()));
    query.addBindValue(toText(event.end()));

    if (!query.exec()) {
        return false;
    }

    event.setId(query.lastInsertId().toInt());
    return true;
}

bool EventRepository::updateEvent(const Event &event)
{
    QSqlQuery query(m_db);
    query.prepare("UPDATE events SET "
                  "title = ?, description = ?, location = ?, category = ?, "
                  "start_time = ?, end_time = ? "
                  "WHERE id = ?");
    query.addBindValue(event.title());
    query.addBindValue(event.description());
    query.addBindValue(event.location());
    query.addBindValue(event.category());
    query.addBindValue(toText(event.start()));
    query.addBindValue(toText(event.end()));
    query.addBindValue(event.id());

    return query.exec() && query.numRowsAffected() == 1;
}

bool EventRepository::removeEvent(int id)
{
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM events WHERE id = ?");
    query.addBindValue(id);

    return query.exec() && query.numRowsAffected() == 1;
}

std::optional<Event> EventRepository::findEvent(int id) const
{
    QSqlQuery query(m_db);
    query.prepare(QString(kSelectColumns) + "WHERE id = ?");
    query.addBindValue(id);

    if (query.exec() && query.next()) {
        return eventFromQuery(query);
    }
    return std::nullopt;
}

QList<Event> EventRepository::eventsForDay(int userId, const QDate &day) const
{
    const QDateTime from(day, QTime(0, 0));
    const QDateTime to(day.addDays(1), QTime(0, 0));
    return eventsInRange(userId, from, to);
}

QList<Event> EventRepository::eventsInRange(int userId, const QDateTime &from,
                                            const QDateTime &to) const
{
    QList<Event> events;

    QSqlQuery query(m_db);
    query.prepare(QString(kSelectColumns)
                  + "WHERE user_id = ? AND start_time >= ? AND start_time < ? "
                    "ORDER BY start_time");
    query.addBindValue(userId);
    query.addBindValue(toText(from));
    query.addBindValue(toText(to));

    if (query.exec()) {
        while (query.next()) {
            events.append(eventFromQuery(query));
        }
    }
    return events;
}

Event EventRepository::eventFromQuery(const QSqlQuery &query)
{
    return Event(query.value(0).toInt(),
                 query.value(1).toInt(),
                 query.value(2).toString(),
                 query.value(3).toString(),
                 query.value(4).toString(),
                 query.value(5).toString(),
                 fromText(query.value(6).toString()),
                 fromText(query.value(7).toString()));
}
