// ------------------------------------------------------------
// LoginDialog.h
// Sign-in window shown when the app starts. Also opens the
// create-account window.
// ------------------------------------------------------------
#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

#include "auth/AuthService.h"
#include "models/User.h"

class QLabel;
class QLineEdit;

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(AuthService &auth, QWidget *parent = nullptr);

    // The user who signed in (only valid after the dialog is accepted).
    User user() const;

private slots:
    void signIn();
    void openRegister();

private:
    AuthService &m_auth;
    User m_user;

    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QLabel *m_errorLabel;
};

#endif // LOGINDIALOG_H
