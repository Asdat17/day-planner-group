// ------------------------------------------------------------
// MainWindow.h
// The main application window: menus, status bar, and the
// central area where the calendar will go.
// ------------------------------------------------------------
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "data/EventRepository.h"
#include "data/ReminderRepository.h"
#include "models/User.h"
#include "ui/ItemEditor.h"

class QAction;
class QCalendarWidget;
class QStackedWidget;
class DayListWidget;
class WeekViewWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(const User &user, EventRepository &events, ReminderRepository &reminders,
               QWidget *parent = nullptr);

    // True if the window was closed with File > Log Out.
    bool loggedOut() const;

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void dateSelected();
    void goToToday();
    void markBusyDays();
    void refreshAll();
    void showMonthView();
    void showWeekView();
    void openReports();
    void openSettings();
    void logOut();
    void showAbout();

private:
    void createMenus();

    User m_user;
    EventRepository &m_events;
    ReminderRepository &m_reminders;
    ItemEditor m_editor;
    bool m_loggedOut = false;

    QStackedWidget *m_views;
    QCalendarWidget *m_calendar;
    DayListWidget *m_dayList;
    WeekViewWidget *m_weekView;
    QAction *m_monthAction;
    QAction *m_weekAction;
};

#endif // MAINWINDOW_H
