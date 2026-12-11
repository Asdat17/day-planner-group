// ------------------------------------------------------------
// ItemDialog.cpp
// Implementation of the add / edit item window.
// ------------------------------------------------------------
#include "ItemDialog.h"

#include <QComboBox>
#include <QDateEdit>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QTimeEdit>
#include <QVBoxLayout>

#include "settings/AppSettings.h"

ItemDialog::ItemDialog(const QDate &date, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Add Item");
    buildForm();

    // Default to the next hour, one hour long.
    QTime start(QTime::currentTime().hour(), 0);
    start = start.addSecs(3600);
    m_dateEdit->setDate(date);
    m_startEdit->setTime(start);
    m_endEdit->setTime(start.addSecs(3600));
    m_priorityBox->setCurrentIndex(Event::PriorityMedium);
    setReminderMinutes(AppSettings::defaultReminderMinutes());
}

ItemDialog::ItemDialog(const Event &event, QWidget *parent)
    : QDialog(parent), m_original(event)
{
    setWindowTitle("Edit Item");
    buildForm();

    m_titleEdit->setText(event.title());
    m_typeBox->setCurrentText(event.type());

    // Items saved before Phase 4 have no category yet.
    if (m_categoryBox->findText(event.category()) == -1) {
        m_categoryBox->setCurrentText("Other");
    } else {
        m_categoryBox->setCurrentText(event.category());
    }
    m_dateEdit->setDate(event.start().date());
    m_startEdit->setTime(event.start().time());
    m_endEdit->setTime(event.end().time());
    m_priorityBox->setCurrentIndex(event.priority());
    m_locationEdit->setText(event.location());
    m_notesEdit->setPlainText(event.description());
}

void ItemDialog::buildForm()
{
    m_titleEdit = new QLineEdit(this);

    m_typeBox = new QComboBox(this);
    m_typeBox->addItem("Task");
    m_typeBox->addItem("Event");

    m_categoryBox = new QComboBox(this);
    m_categoryBox->addItem("School");
    m_categoryBox->addItem("Work");
    m_categoryBox->addItem("Personal");
    m_categoryBox->addItem("Other");

    m_dateEdit = new QDateEdit(this);
    m_dateEdit->setCalendarPopup(true);
    m_dateEdit->setDisplayFormat("MMM d, yyyy");

    m_startEdit = new QTimeEdit(this);
    m_startEdit->setDisplayFormat("h:mm AP");
    m_endEdit = new QTimeEdit(this);
    m_endEdit->setDisplayFormat("h:mm AP");

    // The order matches Event::PriorityLow / Medium / High.
    m_priorityBox = new QComboBox(this);
    m_priorityBox->addItem("Low");
    m_priorityBox->addItem("Medium");
    m_priorityBox->addItem("High");

    // Each choice stores its minutes as hidden data.
    m_reminderBox = new QComboBox(this);
    for (int minutes : AppSettings::reminderChoices()) {
        m_reminderBox->addItem(AppSettings::reminderLabel(minutes), minutes);
    }

    m_locationEdit = new QLineEdit(this);
    m_notesEdit = new QTextEdit(this);
    m_notesEdit->setFixedHeight(70);

    QFormLayout *form = new QFormLayout();
    form->addRow("Title:", m_titleEdit);
    form->addRow("Type:", m_typeBox);
    form->addRow("Category:", m_categoryBox);
    form->addRow("Date:", m_dateEdit);
    form->addRow("Start:", m_startEdit);
    form->addRow("End:", m_endEdit);
    form->addRow("Priority:", m_priorityBox);
    form->addRow("Remind me:", m_reminderBox);
    form->addRow("Location:", m_locationEdit);
    form->addRow("Notes:", m_notesEdit);

    m_errorLabel = new QLabel(this);
    m_errorLabel->setObjectName("errorLabel");
    m_errorLabel->setWordWrap(true);

    QPushButton *saveButton = new QPushButton("Save", this);
    saveButton->setDefault(true);
    QPushButton *cancelButton = new QPushButton("Cancel", this);

    QHBoxLayout *buttons = new QHBoxLayout();
    buttons->addStretch();
    buttons->addWidget(cancelButton);
    buttons->addWidget(saveButton);

    setMinimumWidth(380);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(12);
    layout->addLayout(form);
    layout->addWidget(m_errorLabel);
    layout->addLayout(buttons);

    connect(saveButton, &QPushButton::clicked, this, &ItemDialog::save);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

Event ItemDialog::event() const
{
    Event event = m_original;
    QDate date = m_dateEdit->date();

    event.setTitle(m_titleEdit->text().trimmed());
    event.setType(m_typeBox->currentText());
    event.setCategory(m_categoryBox->currentText());
    event.setStart(QDateTime(date, m_startEdit->time()));
    event.setEnd(QDateTime(date, m_endEdit->time()));
    event.setPriority(m_priorityBox->currentIndex());
    event.setLocation(m_locationEdit->text().trimmed());
    event.setDescription(m_notesEdit->toPlainText().trimmed());
    return event;
}

int ItemDialog::reminderMinutes() const
{
    return m_reminderBox->currentData().toInt();
}

void ItemDialog::setReminderMinutes(int minutes)
{
    int index = m_reminderBox->findData(minutes);
    if (index == -1) {
        index = m_reminderBox->findData(AppSettings::NoReminder);
    }
    m_reminderBox->setCurrentIndex(index);
}

void ItemDialog::save()
{
    // FR-5: check the title and times before saving.
    QString error = event().validate();
    if (!error.isEmpty()) {
        m_errorLabel->setText(error);
        return;
    }
    accept();
}
