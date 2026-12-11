// ------------------------------------------------------------
// SettingsDialog.cpp
// Implementation of the Settings window.
// ------------------------------------------------------------
#include "SettingsDialog.h"

#include <QComboBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>

#include "settings/AppSettings.h"

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Settings");

    // Same choices as the "Remind me" box in the item window.
    m_reminderBox = new QComboBox(this);
    for (int minutes : AppSettings::reminderChoices()) {
        m_reminderBox->addItem(AppSettings::reminderLabel(minutes), minutes);
    }
    m_reminderBox->setCurrentIndex(m_reminderBox->findData(AppSettings::defaultReminderMinutes()));

    // The hidden data is Qt's day number (Monday = 1, Sunday = 7).
    m_weekStartBox = new QComboBox(this);
    m_weekStartBox->addItem("Monday", Qt::Monday);
    m_weekStartBox->addItem("Sunday", Qt::Sunday);
    m_weekStartBox->setCurrentIndex(m_weekStartBox->findData(AppSettings::firstDayOfWeek()));

    QFormLayout *form = new QFormLayout();
    form->addRow("Default reminder:", m_reminderBox);
    form->addRow("Week starts on:", m_weekStartBox);

    QPushButton *saveButton = new QPushButton("Save", this);
    saveButton->setDefault(true);
    QPushButton *cancelButton = new QPushButton("Cancel", this);

    QHBoxLayout *buttons = new QHBoxLayout();
    buttons->addStretch();
    buttons->addWidget(cancelButton);
    buttons->addWidget(saveButton);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addLayout(buttons);

    connect(saveButton, &QPushButton::clicked, this, &SettingsDialog::save);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void SettingsDialog::save()
{
    AppSettings::setDefaultReminderMinutes(m_reminderBox->currentData().toInt());
    AppSettings::setFirstDayOfWeek(m_weekStartBox->currentData().toInt());
    accept();
}
