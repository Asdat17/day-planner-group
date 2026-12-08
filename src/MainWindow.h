// ------------------------------------------------------------
// MainWindow.h
// The main application window: menus, status bar, and the
// central area where the calendar will go.
// ------------------------------------------------------------
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "models/User.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const User &user, QWidget *parent = nullptr);

    // True if the window was closed with File > Log Out.
    bool loggedOut() const;

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void logOut();
    void showAbout();

private:
    void createMenus();

    User m_user;
    bool m_loggedOut = false;
};

#endif // MAINWINDOW_H
