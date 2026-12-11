// ------------------------------------------------------------
// ItemEditor.h
// Opens the add / edit window and saves the result, along
// with the item's reminder. Used by both the day list and
// the week view so the steps are written only once.
// ------------------------------------------------------------
#ifndef ITEMEDITOR_H
#define ITEMEDITOR_H

#include <QDate>

#include "data/EventRepository.h"
#include "data/ReminderRepository.h"

class QWidget;

class ItemEditor
{
public:
    ItemEditor(EventRepository &events, ReminderRepository &reminders, int userId);

    // Each returns true if something was saved, so the caller
    // knows to refresh. parent is the window the dialogs sit on.
    bool addItem(QWidget *parent, const QDate &date);
    bool editItem(QWidget *parent, int id);
    bool deleteItem(QWidget *parent, int id);

private:
    void saveReminder(QWidget *parent, int eventId, int minutes);

    EventRepository &m_events;
    ReminderRepository &m_reminders;
    int m_userId;
};

#endif // ITEMEDITOR_H
