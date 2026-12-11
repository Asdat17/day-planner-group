// ------------------------------------------------------------
// ReminderRepository.h
// Saves and loads reminders. Each event has at most one
// reminder. All queries use prepared statements.
// ------------------------------------------------------------
#ifndef REMINDERREPOSITORY_H
#define REMINDERREPOSITORY_H

#include <QList>
#include <QSqlDatabase>
#include <QSqlQuery>

#include "models/Reminder.h"

class ReminderRepository
{
public:
    explicit ReminderRepository(const QSqlDatabase &db);

    // Replaces the event's reminder with a new one that has not
    // been dismissed yet. Saving an edited event re-arms it.
    bool setReminder(int eventId, int minutesBefore);

    // Deletes the event's reminder, if it has one.
    bool removeReminder(int eventId);

    // Returns the event's reminder, or a Reminder with id -1 if
    // the event has none.
    Reminder reminderForEvent(int eventId);

    // Marks a reminder as shown so it doesn't pop up again.
    bool dismiss(int reminderId);

    // The user's reminders that have not been shown yet.
    QList<Reminder> activeReminders(int userId);

private:
    Reminder readReminder(const QSqlQuery &query);

    QSqlDatabase m_db;
};

#endif // REMINDERREPOSITORY_H
