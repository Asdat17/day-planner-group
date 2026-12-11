// ------------------------------------------------------------
// ReminderNotifier.h
// Checks once a minute for reminders that are due and shows
// a tray notification and a pop-up for each one.
// ------------------------------------------------------------
#ifndef REMINDERNOTIFIER_H
#define REMINDERNOTIFIER_H

#include <QObject>

#include "data/EventRepository.h"
#include "data/ReminderRepository.h"

class QSystemTrayIcon;
class QTimer;
class QWidget;

class ReminderNotifier : public QObject
{
    Q_OBJECT

public:
    // window is where the pop-ups are shown (the main window).
    ReminderNotifier(EventRepository &events, ReminderRepository &reminders,
                     int userId, QWidget *window);

public slots:
    void checkReminders();

private:
    EventRepository &m_events;
    ReminderRepository &m_reminders;
    int m_userId;
    QWidget *m_window;

    QTimer *m_timer;
    QSystemTrayIcon *m_trayIcon = nullptr;

    // True while a pop-up is open, so a timer tick doesn't start
    // a second check at the same time.
    bool m_checking = false;
};

#endif // REMINDERNOTIFIER_H
