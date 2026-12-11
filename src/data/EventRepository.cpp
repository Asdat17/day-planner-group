// ------------------------------------------------------------
// EventRepository.cpp
// Implementation of planner item storage. Dates are saved as
// text in ISO format ("2026-12-07T09:00:00") so they sort
// correctly. Every change is saved right away (FR-3).
// ------------------------------------------------------------
#include "EventRepository.h"

#include <QVariant>

EventRepository::EventRepository(const QSqlDatabase &db)
{
    m_db = db;
}

bool EventRepository::addEvent(Event &event)
{
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO events "
                  "(user_id, title, description, location, category, start_time, end_time, "
                  " type, priority, completed) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");
    query.addBindValue(event.userId());
    query.addBindValue(event.title());
    query.addBindValue(event.description());
    query.addBindValue(event.location());
    query.addBindValue(event.category());
    query.addBindValue(event.start().toString(Qt::ISODate));
    query.addBindValue(event.end().toString(Qt::ISODate));
    query.addBindValue(event.type());
    query.addBindValue(event.priority());
    query.addBindValue(event.isCompleted() ? 1 : 0);

    if (!query.exec()) {
        return false;
    }

    event.setId(query.lastInsertId().toInt());
    return true;
}

bool EventRepository::updateEvent(const Event &event)
{
    QSqlQuery query(m_db);
    query.prepare("UPDATE events SET title = ?, description = ?, location = ?, "
                  "category = ?, start_time = ?, end_time = ?, "
                  "type = ?, priority = ?, completed = ? WHERE id = ?");
    query.addBindValue(event.title());
    query.addBindValue(event.description());
    query.addBindValue(event.location());
    query.addBindValue(event.category());
    query.addBindValue(event.start().toString(Qt::ISODate));
    query.addBindValue(event.end().toString(Qt::ISODate));
    query.addBindValue(event.type());
    query.addBindValue(event.priority());
    query.addBindValue(event.isCompleted() ? 1 : 0);
    query.addBindValue(event.id());

    if (!query.exec()) {
        return false;
    }
    return query.numRowsAffected() == 1;
}

bool EventRepository::removeEvent(int id)
{
    // Delete the event's reminders first so none are left behind.
    QSqlQuery reminderQuery(m_db);
    reminderQuery.prepare("DELETE FROM reminders WHERE event_id = ?");
    reminderQuery.addBindValue(id);
    if (!reminderQuery.exec()) {
        return false;
    }

    QSqlQuery eventQuery(m_db);
    eventQuery.prepare("DELETE FROM events WHERE id = ?");
    eventQuery.addBindValue(id);
    if (!eventQuery.exec()) {
        return false;
    }
    return eventQuery.numRowsAffected() == 1;
}

bool EventRepository::setCompleted(int id, bool completed)
{
    QSqlQuery query(m_db);
    query.prepare("UPDATE events SET completed = ? WHERE id = ?");
    query.addBindValue(completed ? 1 : 0);
    query.addBindValue(id);

    if (!query.exec()) {
        return false;
    }
    return query.numRowsAffected() == 1;
}

Event EventRepository::findEvent(int id)
{
    QSqlQuery query(m_db);
    query.prepare("SELECT id, user_id, title, description, location, category, "
                  "start_time, end_time, type, priority, completed "
                  "FROM events WHERE id = ?");
    query.addBindValue(id);

    if (query.exec() && query.next()) {
        return readEvent(query);
    }
    return Event(); // id is -1, meaning not found
}

QList<Event> EventRepository::eventsForDay(int userId, const QDate &day)
{
    QDateTime from(day, QTime(0, 0));
    QDateTime to(day.addDays(1), QTime(0, 0));
    return eventsInRange(userId, from, to);
}

QList<Event> EventRepository::eventsInRange(int userId, const QDateTime &from,
                                            const QDateTime &to)
{
    QList<Event> events;

    // FR-7: the list is sorted by start time.
    QSqlQuery query(m_db);
    query.prepare("SELECT id, user_id, title, description, location, category, "
                  "start_time, end_time, type, priority, completed FROM events "
                  "WHERE user_id = ? AND start_time >= ? AND start_time < ? "
                  "ORDER BY start_time");
    query.addBindValue(userId);
    query.addBindValue(from.toString(Qt::ISODate));
    query.addBindValue(to.toString(Qt::ISODate));

    if (query.exec()) {
        while (query.next()) {
            events.append(readEvent(query));
        }
    }
    return events;
}

QList<QDate> EventRepository::datesWithEvents(int userId, int year, int month)
{
    QDate firstDay(year, month, 1);
    QDateTime from(firstDay, QTime(0, 0));
    QDateTime to(firstDay.addMonths(1), QTime(0, 0));

    QList<QDate> dates;
    QList<Event> events = eventsInRange(userId, from, to);
    for (const Event &event : events) {
        QDate day = event.start().date();
        if (!dates.contains(day)) {
            dates.append(day);
        }
    }
    return dates;
}

Event EventRepository::readEvent(const QSqlQuery &query)
{
    Event event;
    event.setId(query.value(0).toInt());
    event.setUserId(query.value(1).toInt());
    event.setTitle(query.value(2).toString());
    event.setDescription(query.value(3).toString());
    event.setLocation(query.value(4).toString());
    event.setCategory(query.value(5).toString());
    event.setStart(QDateTime::fromString(query.value(6).toString(), Qt::ISODate));
    event.setEnd(QDateTime::fromString(query.value(7).toString(), Qt::ISODate));
    event.setType(query.value(8).toString());
    event.setPriority(query.value(9).toInt());
    event.setCompleted(query.value(10).toInt() == 1);
    return event;
}
