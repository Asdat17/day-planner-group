// ------------------------------------------------------------
// ReminderRepository.cpp
// Implementation of reminder storage.
// ------------------------------------------------------------
#include "ReminderRepository.h"

#include <QVariant>

ReminderRepository::ReminderRepository(const QSqlDatabase &db)
{
    m_db = db;
}

bool ReminderRepository::setReminder(int eventId, int minutesBefore)
{
    // Only one reminder per event, so remove the old one first.
    if (!removeReminder(eventId)) {
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare("INSERT INTO reminders (event_id, minutes_before, dismissed) "
                  "VALUES (?, ?, 0)");
    query.addBindValue(eventId);
    query.addBindValue(minutesBefore);
    return query.exec();
}

bool ReminderRepository::removeReminder(int eventId)
{
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM reminders WHERE event_id = ?");
    query.addBindValue(eventId);
    return query.exec();
}

Reminder ReminderRepository::reminderForEvent(int eventId)
{
    QSqlQuery query(m_db);
    query.prepare("SELECT id, event_id, minutes_before, dismissed "
                  "FROM reminders WHERE event_id = ?");
    query.addBindValue(eventId);

    if (query.exec() && query.next()) {
        return readReminder(query);
    }
    return Reminder(); // id is -1, meaning no reminder
}

bool ReminderRepository::dismiss(int reminderId)
{
    QSqlQuery query(m_db);
    query.prepare("UPDATE reminders SET dismissed = 1 WHERE id = ?");
    query.addBindValue(reminderId);

    if (!query.exec()) {
        return false;
    }
    return query.numRowsAffected() == 1;
}

QList<Reminder> ReminderRepository::activeReminders(int userId)
{
    QList<Reminder> reminders;

    // Join with events so we only get this user's reminders.
    QSqlQuery query(m_db);
    query.prepare("SELECT reminders.id, reminders.event_id, "
                  "reminders.minutes_before, reminders.dismissed "
                  "FROM reminders JOIN events ON events.id = reminders.event_id "
                  "WHERE events.user_id = ? AND reminders.dismissed = 0");
    query.addBindValue(userId);

    if (query.exec()) {
        while (query.next()) {
            reminders.append(readReminder(query));
        }
    }
    return reminders;
}

Reminder ReminderRepository::readReminder(const QSqlQuery &query)
{
    Reminder reminder;
    reminder.setId(query.value(0).toInt());
    reminder.setEventId(query.value(1).toInt());
    reminder.setMinutesBefore(query.value(2).toInt());
    reminder.setDismissed(query.value(3).toInt() == 1);
    return reminder;
}
