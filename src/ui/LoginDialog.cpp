// ------------------------------------------------------------
// LoginDialog.cpp
// Implementation of the sign-in window.
// ------------------------------------------------------------
#include "LoginDialog.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

#include "RegisterDialog.h"

LoginDialog::LoginDialog(AuthService &auth, QWidget *parent)
    : QDialog(parent), m_auth(auth)
{
    setWindowTitle("Day Planner - Sign In");
    setMinimumWidth(340);

    QLabel *title = new QLabel("Sign in to Day Planner", this);
    title->setObjectName("titleLabel");

    m_usernameEdit = new QLineEdit(this);
    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setEchoMode(QLineEdit::Password);

    QFormLayout *form = new QFormLayout();
    form->addRow("Username:", m_usernameEdit);
    form->addRow("Password:", m_passwordEdit);

    m_errorLabel = new QLabel(this);
    m_errorLabel->setObjectName("errorLabel");
    m_errorLabel->setWordWrap(true);

    QPushButton *signInButton = new QPushButton("Sign In", this);
    signInButton->setDefault(true);
    QPushButton *registerButton = new QPushButton("Create Account", this);

    QHBoxLayout *buttons = new QHBoxLayout();
    buttons->addWidget(registerButton);
    buttons->addStretch();
    buttons->addWidget(signInButton);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(12);
    layout->addWidget(title);
    layout->addLayout(form);
    layout->addWidget(m_errorLabel);
    layout->addLayout(buttons);

    connect(signInButton, &QPushButton::clicked, this, &LoginDialog::signIn);
    connect(registerButton, &QPushButton::clicked, this, &LoginDialog::openRegister);
}

User LoginDialog::user() const
{
    return m_user;
}

void LoginDialog::signIn()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();

    if (!m_auth.login(username, password, m_user)) {
        m_errorLabel->setText(m_auth.lastError());
        m_passwordEdit->clear();
        return;
    }
    accept();
}

void LoginDialog::openRegister()
{
    RegisterDialog dialog(m_auth, this);
    if (dialog.exec() == QDialog::Accepted) {
        // Fill in the new username so the user only has to type the password.
        m_usernameEdit->setText(dialog.username());
        m_passwordEdit->clear();
        m_passwordEdit->setFocus();
        m_errorLabel->setText("");
    }
}
