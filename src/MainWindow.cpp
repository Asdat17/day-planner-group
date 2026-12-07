// ------------------------------------------------------------
// MainWindow.cpp
// Implementation of the main application window.
// ------------------------------------------------------------
#include "MainWindow.h"

#include <QApplication>
#include <QLabel>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Day Planner");
    resize(1000, 700);

    // Placeholder until the calendar view is built.
    QLabel *placeholder = new QLabel("Day Planner - calendar coming soon", this);
    placeholder->setAlignment(Qt::AlignCenter);
    setCentralWidget(placeholder);

    createMenus();

    statusBar()->showMessage("Ready");
}

void MainWindow::createMenus()
{
    // File menu
    QMenu *fileMenu = menuBar()->addMenu("&File");
    QAction *exitAction = fileMenu->addAction("E&xit");
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    // Help menu
    QMenu *helpMenu = menuBar()->addMenu("&Help");
    QAction *aboutAction = helpMenu->addAction("&About");
    connect(aboutAction, &QAction::triggered, this, &MainWindow::showAbout);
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
