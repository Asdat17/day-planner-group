// ------------------------------------------------------------
// RegisterDialog.h
// Window for creating a new account.
// ------------------------------------------------------------
#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

#include <QDialog>

#include "auth/AuthService.h"

class QLabel;
class QLineEdit;

class RegisterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RegisterDialog(AuthService &auth, QWidget *parent = nullptr);

    // The username of the account that was created.
    QString username() const;

private slots:
    void createAccount();

private:
    AuthService &m_auth;

    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QLineEdit *m_confirmEdit;
    QLabel *m_errorLabel;
};

#endif // REGISTERDIALOG_H
