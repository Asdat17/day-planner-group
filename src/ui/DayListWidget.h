// ------------------------------------------------------------
// DayListWidget.h
// The list of items for the selected day, with Add, Edit,
// and Delete buttons and a checkbox to mark items done.
// ------------------------------------------------------------
#ifndef DAYLISTWIDGET_H
#define DAYLISTWIDGET_H

#include <QDate>
#include <QWidget>

#include "data/EventRepository.h"
#include "ItemEditor.h"

class QLabel;
class QListWidget;
class QListWidgetItem;

class DayListWidget : public QWidget
{
    Q_OBJECT

public:
    DayListWidget(EventRepository &events, ItemEditor &editor, int userId,
                  QWidget *parent = nullptr);

    // Shows the items for this day.
    void setDate(const QDate &date);

    // Loads the day's items again, e.g. after a change in the week view.
    void reload();

signals:
    // Sent after an item is added, edited, or deleted, so the
    // calendar can update which days are marked.
    void itemsChanged();

private slots:
    void addItem();
    void editItem();
    void deleteItem();
    void itemChecked(QListWidgetItem *item);

private:
    void showItem(QListWidgetItem *item, const Event &event);
    int selectedItemId();

    EventRepository &m_events;
    ItemEditor &m_editor;
    int m_userId;
    QDate m_date;

    QLabel *m_dateLabel;
    QListWidget *m_list;
};

#endif // DAYLISTWIDGET_H
