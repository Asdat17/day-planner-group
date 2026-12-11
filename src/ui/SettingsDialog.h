// ------------------------------------------------------------
// SettingsDialog.h
// Lets the user pick the default reminder time and the first
// day of the week. Saved with AppSettings.
// ------------------------------------------------------------
#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>

class QComboBox;

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget *parent = nullptr);

private slots:
    void save();

private:
    QComboBox *m_reminderBox;
    QComboBox *m_weekStartBox;
};

#endif // SETTINGSDIALOG_H
