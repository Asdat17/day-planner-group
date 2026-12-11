// ------------------------------------------------------------
// MainWindow.cpp
// Implementation of the main application window.
// ------------------------------------------------------------
#include "MainWindow.h"

#include <QApplication>
#include <QCalendarWidget>
#include <QCloseEvent>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QTextCharFormat>
#include <QVBoxLayout>

#include "ui/DayListWidget.h"

MainWindow::MainWindow(const User &user, EventRepository &events, QWidget *parent)
    : QMainWindow(parent), m_user(user), m_events(events)
{
    setWindowTitle("Day Planner - " + m_user.username());
    resize(1000, 700);

    // Left side: Today button and the month calendar.
    QPushButton *todayButton = new QPushButton("Today", this);
    m_calendar = new QCalendarWidget(this);
    m_calendar->setFirstDayOfWeek(Qt::Monday);
    m_calendar->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    m_calendar->setMinimumWidth(420);

    QVBoxLayout *leftSide = new QVBoxLayout();
    leftSide->addWidget(todayButton, 0, Qt::AlignLeft);
    leftSide->addWidget(m_calendar);
    leftSide->addStretch();

    // Right side: the selected day's items.
    m_dayList = new DayListWidget(m_events, m_user.id(), this);

    QWidget *central = new QWidget(this);
    QHBoxLayout *layout = new QHBoxLayout(central);
    layout->addLayout(leftSide);
    layout->addWidget(m_dayList, 1);
    setCentralWidget(central);

    connect(todayButton, &QPushButton::clicked, this, &MainWindow::goToToday);
    connect(m_calendar, &QCalendarWidget::selectionChanged, this, &MainWindow::dateSelected);
    connect(m_calendar, &QCalendarWidget::currentPageChanged, this, &MainWindow::markBusyDays);
    connect(m_dayList, &DayListWidget::itemsChanged, this, &MainWindow::markBusyDays);

    createMenus();
    markBusyDays();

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
}

void MainWindow::createMenus()
{
    // File menu
    QMenu *fileMenu = menuBar()->addMenu("&File");
    QAction *logOutAction = fileMenu->addAction("&Log Out");
    connect(logOutAction, &QAction::triggered, this, &MainWindow::logOut);
    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction("E&xit");
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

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
