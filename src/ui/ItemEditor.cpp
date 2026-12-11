// ------------------------------------------------------------
// ItemEditor.cpp
// Implementation of adding, editing and deleting items.
// ------------------------------------------------------------
#include "ItemEditor.h"

#include <QMessageBox>

#include "ItemDialog.h"
#include "settings/AppSettings.h"

ItemEditor::ItemEditor(EventRepository &events, ReminderRepository &reminders, int userId)
    : m_events(events), m_reminders(reminders), m_userId(userId)
{
}

bool ItemEditor::addItem(QWidget *parent, const QDate &date)
{
    ItemDialog dialog(date, parent);
    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }

    Event event = dialog.event();
    event.setUserId(m_userId);
    if (!m_events.addEvent(event)) {
        QMessageBox::warning(parent, "Day Planner", "Could not save the item.");
        return false;
    }

    saveReminder(parent, event.id(), dialog.reminderMinutes());
    return true;
}

bool ItemEditor::editItem(QWidget *parent, int id)
{
    if (id == -1) {
        QMessageBox::information(parent, "Day Planner", "Select an item to edit first.");
        return false;
    }

    Event event = m_events.findEvent(id);
    ItemDialog dialog(event, parent);

    // Show the reminder the item already has, or None.
    Reminder reminder = m_reminders.reminderForEvent(id);
    if (reminder.id() == -1) {
        dialog.setReminderMinutes(AppSettings::NoReminder);
    } else {
        dialog.setReminderMinutes(reminder.minutesBefore());
    }

    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }

    if (!m_events.updateEvent(dialog.event())) {
        QMessageBox::warning(parent, "Day Planner", "Could not save the changes.");
        return false;
    }

    saveReminder(parent, id, dialog.reminderMinutes());
    return true;
}

bool ItemEditor::deleteItem(QWidget *parent, int id)
{
    if (id == -1) {
        QMessageBox::information(parent, "Day Planner", "Select an item to delete first.");
        return false;
    }

    // FR-6: confirm before removing an item.
    Event event = m_events.findEvent(id);
    QMessageBox::StandardButton answer = QMessageBox::question(
        parent, "Delete Item", "Delete \"" + event.title() + "\"?");
    if (answer != QMessageBox::Yes) {
        return false;
    }

    // removeEvent() also deletes the item's reminder.
    if (!m_events.removeEvent(id)) {
        QMessageBox::warning(parent, "Day Planner", "Could not delete the item.");
        return false;
    }
    return true;
}

void ItemEditor::saveReminder(QWidget *parent, int eventId, int minutes)
{
    bool ok;
    if (minutes == AppSettings::NoReminder) {
        ok = m_reminders.removeReminder(eventId);
    } else {
        ok = m_reminders.setReminder(eventId, minutes);
    }

    if (!ok) {
        QMessageBox::warning(parent, "Day Planner", "The item was saved, but its reminder was not.");
    }
}
