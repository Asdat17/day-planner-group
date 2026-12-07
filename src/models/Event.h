// ------------------------------------------------------------
// Event.h
// A single calendar event owned by one user. An id of -1
// means the event has not been saved to the database yet.
// ------------------------------------------------------------
#ifndef EVENT_H
#define EVENT_H

#include <QDateTime>
#include <QString>

class Event
{
public:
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

private:
    int m_id = -1;
    int m_userId = -1;
    QString m_title;
    QString m_description;
    QString m_location;
    QString m_category;
    QDateTime m_start;
    QDateTime m_end;
};

#endif // EVENT_H
