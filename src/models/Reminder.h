// ------------------------------------------------------------
// Reminder.h
// A reminder attached to an event, fired a number of minutes
// before the event starts. An id of -1 means not saved yet.
// ------------------------------------------------------------
#ifndef REMINDER_H
#define REMINDER_H

#include <QDateTime>

class Reminder
{
public:
    Reminder() = default;
    Reminder(int id, int eventId, int minutesBefore, bool dismissed)
        : m_id(id), m_eventId(eventId), m_minutesBefore(minutesBefore),
          m_dismissed(dismissed)
    {
    }

    int id() const { return m_id; }
    void setId(int id) { m_id = id; }

    int eventId() const { return m_eventId; }
    void setEventId(int eventId) { m_eventId = eventId; }

    int minutesBefore() const { return m_minutesBefore; }
    void setMinutesBefore(int minutes) { m_minutesBefore = minutes; }

    bool isDismissed() const { return m_dismissed; }
    void setDismissed(bool dismissed) { m_dismissed = dismissed; }

    // True when the pop-up should show: not dismissed yet, we have
    // reached "minutes before" the start, and the event hasn't ended.
    // A reminder missed while the app was closed still shows if the
    // event is still going.
    bool isDue(const QDateTime &start, const QDateTime &end, const QDateTime &now) const
    {
        if (m_dismissed) {
            return false;
        }
        QDateTime remindAt = start.addSecs(-m_minutesBefore * 60);
        return now >= remindAt && now < end;
    }

private:
    int m_id = -1;
    int m_eventId = -1;
    int m_minutesBefore = 0;
    bool m_dismissed = false;
};

#endif // REMINDER_H
