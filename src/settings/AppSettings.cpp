// ------------------------------------------------------------
// AppSettings.cpp
// Implementation of the saved preferences. QSettings uses the
// organization and app names set in main.cpp.
// ------------------------------------------------------------
#include "AppSettings.h"

#include <QSettings>

int AppSettings::defaultReminderMinutes()
{
    QSettings settings;
    return settings.value("defaultReminderMinutes", 15).toInt();
}

void AppSettings::setDefaultReminderMinutes(int minutes)
{
    QSettings settings;
    settings.setValue("defaultReminderMinutes", minutes);
}

int AppSettings::firstDayOfWeek()
{
    QSettings settings;
    int day = settings.value("firstDayOfWeek", Qt::Monday).toInt();

    // Only Monday and Sunday are offered, so fall back to Monday.
    if (day != Qt::Sunday) {
        day = Qt::Monday;
    }
    return day;
}

void AppSettings::setFirstDayOfWeek(int day)
{
    QSettings settings;
    settings.setValue("firstDayOfWeek", day);
}

QList<int> AppSettings::reminderChoices()
{
    return {NoReminder, 5, 10, 15, 30, 60, 1440};
}

QString AppSettings::reminderLabel(int minutes)
{
    if (minutes == NoReminder) {
        return "None";
    }
    if (minutes == 1440) {
        return "1 day before";
    }
    if (minutes == 60) {
        return "1 hour before";
    }
    return QString::number(minutes) + " minutes before";
}
