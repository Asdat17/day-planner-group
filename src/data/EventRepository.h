// ------------------------------------------------------------
// EventRepository.h
// Saves, loads, and deletes planner items in the database.
// All queries use prepared statements with bound values.
// ------------------------------------------------------------
#ifndef EVENTREPOSITORY_H
#define EVENTREPOSITORY_H

#include <QDate>
#include <QDateTime>
#include <QList>
#include <QSqlDatabase>
#include <QSqlQuery>

#include "models/Event.h"

class EventRepository
{
public:
    explicit EventRepository(const QSqlDatabase &db);

    // Inserts the event and stores the new id in event.
    bool addEvent(Event &event);
    bool updateEvent(const Event &event);

    // Deletes the event and any reminders attached to it.
    bool removeEvent(int id);

    // Marks an item as done or not done.
    bool setCompleted(int id, bool completed);

    // Returns the event, or an Event with id -1 if it was not found.
    Event findEvent(int id);

    // Events that start on the given day, sorted by start time.
    QList<Event> eventsForDay(int userId, const QDate &day);

    // Events that start between from and to, sorted by start time.
    QList<Event> eventsInRange(int userId, const QDateTime &from, const QDateTime &to);

    // Each day in the month that has at least one item (no repeats).
    QList<QDate> datesWithEvents(int userId, int year, int month);

private:
    Event readEvent(const QSqlQuery &query);

    QSqlDatabase m_db;
};

#endif // EVENTREPOSITORY_H
