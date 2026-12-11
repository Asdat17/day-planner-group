// ------------------------------------------------------------
// RegisterDialog.cpp
// Implementation of the create-account window.
// ------------------------------------------------------------
#include "RegisterDialog.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

RegisterDialog::RegisterDialog(AuthService &auth, QWidget *parent)
    : QDialog(parent), m_auth(auth)
{
    setWindowTitle("Create Account");
    setMinimumWidth(360);

    QLabel *title = new QLabel("Create an account", this);
    title->setObjectName("titleLabel");

    m_usernameEdit = new QLineEdit(this);
    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_confirmEdit = new QLineEdit(this);
    m_confirmEdit->setEchoMode(QLineEdit::Password);

    QFormLayout *form = new QFormLayout();
    form->addRow("Username:", m_usernameEdit);
    form->addRow("Password:", m_passwordEdit);
    form->addRow("Confirm password:", m_confirmEdit);

    m_errorLabel = new QLabel(this);
    m_errorLabel->setObjectName("errorLabel");
    m_errorLabel->setWordWrap(true);

    QPushButton *createButton = new QPushButton("Create Account", this);
    createButton->setDefault(true);
    QPushButton *cancelButton = new QPushButton("Cancel", this);

    QHBoxLayout *buttons = new QHBoxLayout();
    buttons->addStretch();
    buttons->addWidget(cancelButton);
    buttons->addWidget(createButton);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(12);
    layout->addWidget(title);
    layout->addLayout(form);
    layout->addWidget(m_errorLabel);
    layout->addLayout(buttons);

    connect(createButton, &QPushButton::clicked, this, &RegisterDialog::createAccount);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

QString RegisterDialog::username() const
{
    return m_usernameEdit->text().trimmed();
}

void RegisterDialog::createAccount()
{
    QString error = m_auth.registerUser(username(),
                                        m_passwordEdit->text(),
                                        m_confirmEdit->text());
    if (!error.isEmpty()) {
        m_errorLabel->setText(error);
        return;
    }
    accept();
}
