// ------------------------------------------------------------
// MainWindow.cpp
// Implementation of the main application window.
// ------------------------------------------------------------
#include "MainWindow.h"

#include <QActionGroup>
#include <QApplication>
#include <QCalendarWidget>
#include <QCloseEvent>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QStatusBar>
#include <QTextCharFormat>
#include <QVBoxLayout>

#include "settings/AppSettings.h"
#include "ui/DayListWidget.h"
#include "ui/ReminderNotifier.h"
#include "ui/ReportsWindow.h"
#include "ui/SettingsDialog.h"
#include "ui/WeekViewWidget.h"

MainWindow::MainWindow(const User &user, EventRepository &events,
                       ReminderRepository &reminders, QWidget *parent)
    : QMainWindow(parent), m_user(user), m_events(events), m_reminders(reminders),
      m_editor(events, reminders, user.id())
{
    setWindowTitle("Day Planner - " + m_user.username());
    resize(1000, 700);

    // Left side: Today button and the month calendar.
    QPushButton *todayButton = new QPushButton("Today", this);
    m_calendar = new QCalendarWidget(this);
    m_calendar->setFirstDayOfWeek(Qt::DayOfWeek(AppSettings::firstDayOfWeek()));
    m_calendar->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    m_calendar->setMinimumWidth(420);

    QVBoxLayout *leftSide = new QVBoxLayout();
    leftSide->addWidget(todayButton, 0, Qt::AlignLeft);
    leftSide->addWidget(m_calendar);
    leftSide->addStretch();

    // Right side: the selected day's items.
    m_dayList = new DayListWidget(m_events, m_editor, m_user.id(), this);

    // Page 0: month calendar and day list.
    QWidget *monthPage = new QWidget(this);
    QHBoxLayout *monthLayout = new QHBoxLayout(monthPage);
    monthLayout->setContentsMargins(12, 12, 12, 12);
    monthLayout->setSpacing(16);
    monthLayout->addLayout(leftSide);
    monthLayout->addWidget(m_dayList, 1);

    // Page 1: the week view. View > Month / Week switches pages.
    m_weekView = new WeekViewWidget(m_events, m_editor, m_user.id(), this);

    m_views = new QStackedWidget(this);
    m_views->addWidget(monthPage);
    m_views->addWidget(m_weekView);
    setCentralWidget(m_views);

    connect(todayButton, &QPushButton::clicked, this, &MainWindow::goToToday);
    connect(m_calendar, &QCalendarWidget::selectionChanged, this, &MainWindow::dateSelected);
    connect(m_calendar, &QCalendarWidget::currentPageChanged, this, &MainWindow::markBusyDays);
    connect(m_dayList, &DayListWidget::itemsChanged, this, &MainWindow::refreshAll);
    connect(m_weekView, &WeekViewWidget::itemsChanged, this, &MainWindow::refreshAll);

    createMenus();
    markBusyDays();

    // Starts the once-a-minute reminder check. The window owns it,
    // so it stops when the user logs out.
    new ReminderNotifier(m_events, m_reminders, m_user.id(), this);

    statusBar()->showMessage("Signed in as " + m_user.username());
}

bool MainWindow::loggedOut() const
{
    return m_loggedOut;
}

void MainWindow::dateSelected()
{
    m_dayList->setDate(m_calendar->selectedDate());
}

void MainWindow::goToToday()
{
    m_calendar->setSelectedDate(QDate::currentDate());
    m_calendar->showToday();
}

void MainWindow::markBusyDays()
{
    // Clear the old marks, then make each day that has items bold.
    m_calendar->setDateTextFormat(QDate(), QTextCharFormat());

    QTextCharFormat busy;
    busy.setFontWeight(QFont::Bold);
    busy.setBackground(QColor(220, 235, 255));

    QList<QDate> dates = m_events.datesWithEvents(m_user.id(),
                                                  m_calendar->yearShown(),
                                                  m_calendar->monthShown());
    for (const QDate &date : dates) {
        m_calendar->setDateTextFormat(date, busy);
    }

    // Today stands out in the accent color (bold too if it has items).
    QDate today = QDate::currentDate();
    QTextCharFormat todayFormat = m_calendar->dateTextFormat(today);
    todayFormat.setBackground(QColor("steelblue"));
    todayFormat.setForeground(Qt::white);
    m_calendar->setDateTextFormat(today, todayFormat);
}

void MainWindow::refreshAll()
{
    // An item changed in one view, so update the others too.
    markBusyDays();
    m_dayList->reload();
    m_weekView->reload();
}

void MainWindow::showMonthView()
{
    m_views->setCurrentIndex(0);
    m_monthAction->setChecked(true);
}

void MainWindow::showWeekView()
{
    // Open the week of the day picked on the calendar.
    m_weekView->setWeekContaining(m_calendar->selectedDate());
    m_views->setCurrentIndex(1);
    m_weekAction->setChecked(true);
}

void MainWindow::openReports()
{
    ReportsWindow reports(m_events, m_user.id(), this);
    reports.exec();
}

void MainWindow::openSettings()
{
    SettingsDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    // Use the new first day of the week straight away.
    m_calendar->setFirstDayOfWeek(Qt::DayOfWeek(AppSettings::firstDayOfWeek()));
    m_weekView->setWeekContaining(m_calendar->selectedDate());
}

void MainWindow::createMenus()
{
    // File menu
    QMenu *fileMenu = menuBar()->addMenu("&File");
    QAction *settingsAction = fileMenu->addAction("&Settings...");
    connect(settingsAction, &QAction::triggered, this, &MainWindow::openSettings);
    QAction *logOutAction = fileMenu->addAction("&Log Out");
    connect(logOutAction, &QAction::triggered, this, &MainWindow::logOut);
    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction("E&xit");
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    // View menu: only one of Month / Week can be ticked.
    QMenu *viewMenu = menuBar()->addMenu("&View");
    m_monthAction = viewMenu->addAction("&Month");
    m_monthAction->setShortcut(QKeySequence("Ctrl+1"));
    m_monthAction->setCheckable(true);
    m_monthAction->setChecked(true);
    m_weekAction = viewMenu->addAction("&Week");
    m_weekAction->setShortcut(QKeySequence("Ctrl+2"));
    m_weekAction->setCheckable(true);

    QActionGroup *viewGroup = new QActionGroup(this);
    viewGroup->addAction(m_monthAction);
    viewGroup->addAction(m_weekAction);
    connect(m_monthAction, &QAction::triggered, this, &MainWindow::showMonthView);
    connect(m_weekAction, &QAction::triggered, this, &MainWindow::showWeekView);

    // Reports menu
    QMenu *reportsMenu = menuBar()->addMenu("&Reports");
    QAction *reportsAction = reportsMenu->addAction("&Show Reports...");
    connect(reportsAction, &QAction::triggered, this, &MainWindow::openReports);

    // Help menu
    QMenu *helpMenu = menuBar()->addMenu("&Help");
    QAction *aboutAction = helpMenu->addAction("&About");
    connect(aboutAction, &QAction::triggered, this, &MainWindow::showAbout);
}

void MainWindow::logOut()
{
    m_loggedOut = true;
    close();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // Stop app.exec() in main.cpp, which then either exits or
    // shows the sign-in window again after a log out.
    event->accept();
    QApplication::quit();
}

void MainWindow::showAbout()
{
    QString text = QString("<b>%1</b><br>Version %2<br><br>"
                           "A desktop day planner built with Qt 6 and C++.<br>"
                           "CSC 470 project.")
                       .arg(QApplication::applicationName(),
                            QApplication::applicationVersion());

    QMessageBox::about(this, "About Day Planner", text);
}
