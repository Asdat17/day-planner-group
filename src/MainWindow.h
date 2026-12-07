// ------------------------------------------------------------
// MainWindow.h
// The main application window: menus, status bar, and the
// central area where the calendar will go.
// ------------------------------------------------------------
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void showAbout();

private:
    void createMenus();
};

#endif // MAINWINDOW_H
