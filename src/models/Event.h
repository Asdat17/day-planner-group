// ------------------------------------------------------------
// Event.h
// A single planner item owned by one user. It can be a
// "Task" or an "Event". An id of -1 means the item has not
// been saved to the database yet.
// ------------------------------------------------------------
#ifndef EVENT_H
#define EVENT_H

#include <QDateTime>
#include <QString>

class Event
{
public:
    // Priority values stored in the database.
    static const int PriorityLow = 0;
    static const int PriorityMedium = 1;
    static const int PriorityHigh = 2;

    Event() = default;
    Event(int id, int userId, const QString &title, const QString &description,
          const QString &location, const QString &category,
          const QDateTime &start, const QDateTime &end)
        : m_id(id), m_userId(userId), m_title(title), m_description(description),
          m_location(location), m_category(category), m_start(start), m_end(end)
    {
    }

    int id() const { return m_id; }
    void setId(int id) { m_id = id; }

    int userId() const { return m_userId; }
    void setUserId(int userId) { m_userId = userId; }

    QString title() const { return m_title; }
    void setTitle(const QString &title) { m_title = title; }

    QString description() const { return m_description; }
    void setDescription(const QString &description) { m_description = description; }

    QString location() const { return m_location; }
    void setLocation(const QString &location) { m_location = location; }

    QString category() const { return m_category; }
    void setCategory(const QString &category) { m_category = category; }

    QDateTime start() const { return m_start; }
    void setStart(const QDateTime &start) { m_start = start; }

    QDateTime end() const { return m_end; }
    void setEnd(const QDateTime &end) { m_end = end; }

    QString type() const { return m_type; }
    void setType(const QString &type) { m_type = type; }

    int priority() const { return m_priority; }
    void setPriority(int priority) { m_priority = priority; }

    bool isCompleted() const { return m_completed; }
    void setCompleted(bool completed) { m_completed = completed; }

    // FR-10: past its end time and not done yet.
    bool isOverdue(const QDateTime &now) const
    {
        return !m_completed && m_end < now;
    }

    // FR-5: returns an empty string if the item can be saved,
    // otherwise a message saying what is wrong.
    QString validate() const
    {
        if (m_title.trimmed().isEmpty()) {
            return "Please enter a title.";
        }
        if (!m_start.isValid() || !m_end.isValid()) {
            return "Please enter a valid date and time.";
        }
        if (m_end <= m_start) {
            return "End time must be after the start time.";
        }
        return "";
    }

private:
    int m_id = -1;
    int m_userId = -1;
    QString m_title;
    QString m_description;
    QString m_location;
    QString m_category;
    QDateTime m_start;
    QDateTime m_end;
    QString m_type = "Event";
    int m_priority = PriorityMedium;
    bool m_completed = false;
};

#endif // EVENT_H
