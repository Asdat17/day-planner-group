// ------------------------------------------------------------
// MainWindow.h
// The main application window: menus, status bar, and the
// central area where the calendar will go.
// ------------------------------------------------------------
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "data/EventRepository.h"
#include "models/User.h"

class QCalendarWidget;
class DayListWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(const User &user, EventRepository &events, QWidget *parent = nullptr);

    // True if the window was closed with File > Log Out.
    bool loggedOut() const;

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void dateSelected();
    void goToToday();
    void markBusyDays();
    void logOut();
    void showAbout();

private:
    void createMenus();

    User m_user;
    EventRepository &m_events;
    bool m_loggedOut = false;

    QCalendarWidget *m_calendar;
    DayListWidget *m_dayList;
};

#endif // MAINWINDOW_H
