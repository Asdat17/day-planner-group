// ------------------------------------------------------------
// WeekViewWidget.cpp
// Implementation of the 7-day week view.
// ------------------------------------------------------------
#include "WeekViewWidget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

#include "reports/ReportBuilder.h"
#include "settings/AppSettings.h"

WeekViewWidget::WeekViewWidget(EventRepository &events, ItemEditor &editor, int userId,
                               QWidget *parent)
    : QWidget(parent), m_events(events), m_editor(editor), m_userId(userId)
{
    // Top row: week title and the buttons to move between weeks.
    m_titleLabel = new QLabel(this);
    m_titleLabel->setObjectName("titleLabel"); // big and bold, see main.cpp

    QPushButton *previousButton = new QPushButton("< Prev", this);
    QPushButton *thisWeekButton = new QPushButton("This Week", this);
    QPushButton *nextButton = new QPushButton("Next >", this);

    QHBoxLayout *topRow = new QHBoxLayout();
    topRow->addWidget(m_titleLabel);
    topRow->addStretch();
    topRow->addWidget(previousButton);
    topRow->addWidget(thisWeekButton);
    topRow->addWidget(nextButton);

    // One column per day: a heading and a list of items.
    QHBoxLayout *days = new QHBoxLayout();
    for (int i = 0; i < 7; i++) {
        QLabel *dayLabel = new QLabel(this);
        dayLabel->setAlignment(Qt::AlignCenter);

        QListWidget *dayList = new QListWidget(this);
        dayList->setWordWrap(true);
        connect(dayList, &QListWidget::itemDoubleClicked, this, &WeekViewWidget::editItem);

        QVBoxLayout *column = new QVBoxLayout();
        column->addWidget(dayLabel);
        column->addWidget(dayList);
        days->addLayout(column);

        m_dayLabels.append(dayLabel);
        m_dayLists.append(dayList);
    }

    QLabel *hint = new QLabel("Double-click an item to edit it.", this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->setSpacing(10);
    layout->addLayout(topRow);
    layout->addLayout(days, 1);
    layout->addWidget(hint);

    connect(previousButton, &QPushButton::clicked, this, &WeekViewWidget::previousWeek);
    connect(thisWeekButton, &QPushButton::clicked, this, &WeekViewWidget::thisWeek);
    connect(nextButton, &QPushButton::clicked, this, &WeekViewWidget::nextWeek);

    setWeekContaining(QDate::currentDate());
}

void WeekViewWidget::setWeekContaining(const QDate &date)
{
    // Go back to the first day of the week (Monday or Sunday).
    m_weekStart = ReportBuilder::weekStart(date, AppSettings::firstDayOfWeek());
    reload();
}

void WeekViewWidget::reload()
{
    QDate weekEnd = m_weekStart.addDays(6);
    m_titleLabel->setText("Week of " + m_weekStart.toString("MMM d") + " - "
                          + weekEnd.toString("MMM d, yyyy"));

    // Headings, and empty the lists.
    for (int i = 0; i < 7; i++) {
        QDate day = m_weekStart.addDays(i);
        QString heading = day.toString("ddd\nMMM d");
        if (day == QDate::currentDate()) {
            heading = "<b>" + day.toString("ddd") + "<br>" + day.toString("MMM d") + "</b>";
        }
        m_dayLabels[i]->setText(heading);
        m_dayLists[i]->clear();
    }

    // Put each item in its day's column. They come back sorted by start time.
    QDateTime from(m_weekStart, QTime(0, 0));
    QDateTime to(m_weekStart.addDays(7), QTime(0, 0));
    QList<Event> events = m_events.eventsInRange(m_userId, from, to);
    QDateTime now = QDateTime::currentDateTime();

    for (const Event &event : events) {
        int column = m_weekStart.daysTo(event.start().date());

        QString text = event.start().toString("h:mm AP") + "\n" + event.title();
        if (event.isCompleted()) {
            text += " (Done)";
        }

        QListWidgetItem *item = new QListWidgetItem(text, m_dayLists[column]);
        item->setData(Qt::UserRole, event.id());
        item->setToolTip(event.title() + "\n" + event.start().toString("h:mm AP") + " - "
                         + event.end().toString("h:mm AP"));

        // FR-10: overdue items in red, same as the day list.
        if (event.isOverdue(now)) {
            item->setForeground(Qt::red);
        }
    }
}

void WeekViewWidget::previousWeek()
{
    m_weekStart = m_weekStart.addDays(-7);
    reload();
}

void WeekViewWidget::nextWeek()
{
    m_weekStart = m_weekStart.addDays(7);
    reload();
}

void WeekViewWidget::thisWeek()
{
    setWeekContaining(QDate::currentDate());
}

void WeekViewWidget::editItem(QListWidgetItem *item)
{
    int id = item->data(Qt::UserRole).toInt();
    if (m_editor.editItem(this, id)) {
        reload();
        emit itemsChanged();
    }
}
