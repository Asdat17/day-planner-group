// ------------------------------------------------------------
// MainWindow.cpp
// Implementation of the main application window.
// ------------------------------------------------------------
#include "MainWindow.h"

#include <QApplication>
#include <QCloseEvent>
#include <QLabel>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>

MainWindow::MainWindow(const User &user, QWidget *parent)
    : QMainWindow(parent), m_user(user)
{
    setWindowTitle("Day Planner - " + m_user.username());
    resize(1000, 700);

    // Placeholder until the calendar view is built.
    QLabel *placeholder = new QLabel("Day Planner - calendar coming soon", this);
    placeholder->setAlignment(Qt::AlignCenter);
    setCentralWidget(placeholder);

    createMenus();

    statusBar()->showMessage("Signed in as " + m_user.username());
}

bool MainWindow::loggedOut() const
{
    return m_loggedOut;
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
