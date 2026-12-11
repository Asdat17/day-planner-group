// ------------------------------------------------------------
// WeekViewWidget.h
// Shows one week as seven columns, one per day, with that
// day's items in order of start time.
// ------------------------------------------------------------
#ifndef WEEKVIEWWIDGET_H
#define WEEKVIEWWIDGET_H

#include <QDate>
#include <QList>
#include <QWidget>

#include "data/EventRepository.h"
#include "ItemEditor.h"

class QLabel;
class QListWidget;
class QListWidgetItem;

class WeekViewWidget : public QWidget
{
    Q_OBJECT

public:
    WeekViewWidget(EventRepository &events, ItemEditor &editor, int userId,
                   QWidget *parent = nullptr);

    // Shows the week that has this date in it.
    void setWeekContaining(const QDate &date);

    // Loads the week's items again.
    void reload();

signals:
    // Sent after an item is edited from the week view.
    void itemsChanged();

private slots:
    void previousWeek();
    void nextWeek();
    void thisWeek();
    void editItem(QListWidgetItem *item);

private:
    EventRepository &m_events;
    ItemEditor &m_editor;
    int m_userId;
    QDate m_weekStart;

    QLabel *m_titleLabel;
    QList<QLabel *> m_dayLabels;
    QList<QListWidget *> m_dayLists;
};

#endif // WEEKVIEWWIDGET_H
