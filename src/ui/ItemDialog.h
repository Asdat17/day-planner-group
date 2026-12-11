// ------------------------------------------------------------
// ItemDialog.h
// Window for adding a new item or editing an existing one.
// ------------------------------------------------------------
#ifndef ITEMDIALOG_H
#define ITEMDIALOG_H

#include <QDate>
#include <QDialog>

#include "models/Event.h"

class QComboBox;
class QDateEdit;
class QLabel;
class QLineEdit;
class QTextEdit;
class QTimeEdit;

class ItemDialog : public QDialog
{
    Q_OBJECT

public:
    // For a new item: fields start empty on the given date.
    ItemDialog(const QDate &date, QWidget *parent = nullptr);

    // For editing: fields are filled in from the item.
    ItemDialog(const Event &event, QWidget *parent = nullptr);

    // The item built from what the user typed. Keeps the id and
    // user id of the item that was passed in for editing.
    Event event() const;

    // Minutes before the start for the reminder, or
    // AppSettings::NoReminder for none.
    int reminderMinutes() const;
    void setReminderMinutes(int minutes);

private slots:
    void save();

private:
    void buildForm();

    Event m_original;

    QLineEdit *m_titleEdit;
    QComboBox *m_typeBox;
    QComboBox *m_categoryBox;
    QDateEdit *m_dateEdit;
    QTimeEdit *m_startEdit;
    QTimeEdit *m_endEdit;
    QComboBox *m_priorityBox;
    QComboBox *m_reminderBox;
    QLineEdit *m_locationEdit;
    QTextEdit *m_notesEdit;
    QLabel *m_errorLabel;
};

#endif // ITEMDIALOG_H
