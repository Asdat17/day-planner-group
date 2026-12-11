// ------------------------------------------------------------
// ReminderNotifier.cpp
// Implementation of the once-a-minute reminder check.
// ------------------------------------------------------------
#include "ReminderNotifier.h"

#include <QApplication>
#include <QDateTime>
#include <QMessageBox>
#include <QStyle>
#include <QSystemTrayIcon>
#include <QTimer>
#include <QWidget>

ReminderNotifier::ReminderNotifier(EventRepository &events, ReminderRepository &reminders,
                                   int userId, QWidget *window)
    : QObject(window), m_events(events), m_reminders(reminders),
      m_userId(userId), m_window(window)
{
    // The tray icon is only for notifications. Some systems don't
    // have a tray, and then the pop-up alone is used.
    if (QSystemTrayIcon::isSystemTrayAvailable()) {
        m_trayIcon = new QSystemTrayIcon(this);
        m_trayIcon->setIcon(QApplication::style()->standardIcon(QStyle::SP_MessageBoxInformation));
        m_trayIcon->setToolTip("Day Planner");
        m_trayIcon->show();
    }

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &ReminderNotifier::checkReminders);
    m_timer->start(60 * 1000); // every minute

    // Also check right after sign-in, once the window is showing.
    QTimer::singleShot(1000, this, &ReminderNotifier::checkReminders);
}

void ReminderNotifier::checkReminders()
{
    if (m_checking) {
        return;
    }
    m_checking = true;

    QDateTime now = QDateTime::currentDateTime();
    QList<Reminder> reminders = m_reminders.activeReminders(m_userId);

    for (const Reminder &reminder : reminders) {
        Event event = m_events.findEvent(reminder.eventId());

        // Skip items that are already done.
        if (event.id() == -1 || event.isCompleted()) {
            continue;
        }
        if (!reminder.isDue(event.start(), event.end(), now)) {
            continue;
        }

        // Dismiss first, so it never shows twice.
        m_reminders.dismiss(reminder.id());

        QString when = event.start().toString("h:mm AP 'on' dddd, MMM d");
        QString text = event.title() + " starts at " + when + ".";
        if (!event.location().isEmpty()) {
            text += "\nLocation: " + event.location();
        }

        if (m_trayIcon != nullptr) {
            m_trayIcon->showMessage("Reminder: " + event.title(), text);
        }
        QMessageBox::information(m_window, "Reminder", text);
    }

    m_checking = false;
}
