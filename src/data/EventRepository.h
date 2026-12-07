// ------------------------------------------------------------
// EventRepository.h
// Saves, loads, and deletes events in the database.
// All queries use prepared statements with bound values.
// ------------------------------------------------------------
#ifndef EVENTREPOSITORY_H
#define EVENTREPOSITORY_H

#include <optional>

#include <QDate>
#include <QDateTime>
#include <QList>
#include <QSqlDatabase>

#include "models/Event.h"

class QSqlQuery;

class EventRepository
{
public:
    explicit EventRepository(const QSqlDatabase &db);

    // Inserts the event and stores the new id in event.
    bool addEvent(Event &event);
    bool updateEvent(const Event &event);
    bool removeEvent(int id);

    std::optional<Event> findEvent(int id) const;

    // Events that start on the given day, sorted by start time.
    QList<Event> eventsForDay(int userId, const QDate &day) const;

    // Events that start in [from, to), sorted by start time.
    QList<Event> eventsInRange(int userId, const QDateTime &from, const QDateTime &to) const;

private:
    static Event eventFromQuery(const QSqlQuery &query);

    QSqlDatabase m_db;
};

#endif // EVENTREPOSITORY_H
