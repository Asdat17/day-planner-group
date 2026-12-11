// ------------------------------------------------------------
// AppSettings.h
// The user's preferences, saved with QSettings so they are
// kept between runs. All functions are static, so there is
// no object to create.
// ------------------------------------------------------------
#ifndef APPSETTINGS_H
#define APPSETTINGS_H

#include <QList>
#include <QString>

class AppSettings
{
public:
    // Minutes value that means "no reminder".
    static const int NoReminder = -1;

    // Reminder time picked for new items. Starts at 15 minutes.
    static int defaultReminderMinutes();
    static void setDefaultReminderMinutes(int minutes);

    // First day of the week: Qt::Monday (1) or Qt::Sunday (7).
    static int firstDayOfWeek();
    static void setFirstDayOfWeek(int day);

    // The choices shown in the "Remind me" boxes, in minutes.
    static QList<int> reminderChoices();

    // Text for a choice, e.g. "15 minutes before" or "None".
    static QString reminderLabel(int minutes);
};

#endif // APPSETTINGS_H
