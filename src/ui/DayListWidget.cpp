// ------------------------------------------------------------
// DayListWidget.cpp
// Implementation of the selected day's item list.
// ------------------------------------------------------------
#include "DayListWidget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

#include "ItemDialog.h"

DayListWidget::DayListWidget(EventRepository &events, int userId, QWidget *parent)
    : QWidget(parent), m_events(events), m_userId(userId)
{
    m_dateLabel = new QLabel(this);
    QFont font = m_dateLabel->font();
    font.setPointSize(font.pointSize() + 3);
    font.setBold(true);
    m_dateLabel->setFont(font);

    m_list = new QListWidget(this);

    QPushButton *addButton = new QPushButton("Add", this);
    QPushButton *editButton = new QPushButton("Edit", this);
    QPushButton *deleteButton = new QPushButton("Delete", this);

    QHBoxLayout *buttons = new QHBoxLayout();
    buttons->addWidget(addButton);
    buttons->addWidget(editButton);
    buttons->addWidget(deleteButton);
    buttons->addStretch();

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_dateLabel);
    layout->addWidget(m_list);
    layout->addLayout(buttons);

    connect(addButton, &QPushButton::clicked, this, &DayListWidget::addItem);
    connect(editButton, &QPushButton::clicked, this, &DayListWidget::editItem);
    connect(deleteButton, &QPushButton::clicked, this, &DayListWidget::deleteItem);
    connect(m_list, &QListWidget::itemDoubleClicked, this, &DayListWidget::editItem);
    connect(m_list, &QListWidget::itemChanged, this, &DayListWidget::itemChecked);

    setDate(QDate::currentDate());
}

void DayListWidget::setDate(const QDate &date)
{
    m_date = date;
    m_dateLabel->setText(date.toString("dddd, MMMM d, yyyy"));
    reload();
}

void DayListWidget::reload()
{
    // Turn off signals while filling the list, otherwise setting
    // each checkbox would call itemChecked().
    m_list->blockSignals(true);
    m_list->clear();

    // FR-1, FR-4, FR-7: load this day's items from the database, sorted by time.
    QList<Event> events = m_events.eventsForDay(m_userId, m_date);
    for (const Event &event : events) {
        QListWidgetItem *item = new QListWidgetItem(m_list);
        item->setData(Qt::UserRole, event.id());
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        showItem(item, event);
    }

    if (events.isEmpty()) {
        QListWidgetItem *item = new QListWidgetItem("No items for this day.", m_list);
        item->setFlags(Qt::NoItemFlags);
    }

    m_list->blockSignals(false);
}

void DayListWidget::showItem(QListWidgetItem *item, const Event &event)
{
    QStringList priorityNames = {"Low", "Medium", "High"};

    QString text = event.start().toString("h:mm AP") + " - "
                   + event.end().toString("h:mm AP") + "   "
                   + "[" + event.type() + "] " + event.title();
    if (!event.location().isEmpty()) {
        text += " (" + event.location() + ")";
    }
    text += "  - " + priorityNames.value(event.priority(), "Medium");

    // FR-10: flag items that are past due in red.
    bool overdue = event.isOverdue(QDateTime::currentDateTime());
    if (overdue) {
        text += "  (Overdue)";
        item->setForeground(Qt::red);
    } else {
        item->setForeground(m_list->palette().text());
    }
    item->setText(text);

    // FR-9: the checkbox shows whether the item is done.
    if (event.isCompleted()) {
        item->setCheckState(Qt::Checked);
    } else {
        item->setCheckState(Qt::Unchecked);
    }
}

int DayListWidget::selectedItemId()
{
    QListWidgetItem *item = m_list->currentItem();
    if (item == nullptr) {
        return -1;
    }

    QVariant id = item->data(Qt::UserRole);
    if (!id.isValid()) {
        return -1; // the "No items" line
    }
    return id.toInt();
}

void DayListWidget::addItem()
{
    ItemDialog dialog(m_date, this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    Event event = dialog.event();
    event.setUserId(m_userId);
    if (!m_events.addEvent(event)) {
        QMessageBox::warning(this, "Day Planner", "Could not save the item.");
        return;
    }

    reload();
    emit itemsChanged();
}

void DayListWidget::editItem()
{
    int id = selectedItemId();
    if (id == -1) {
        QMessageBox::information(this, "Day Planner", "Select an item to edit first.");
        return;
    }

    Event event = m_events.findEvent(id);
    ItemDialog dialog(event, this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    if (!m_events.updateEvent(dialog.event())) {
        QMessageBox::warning(this, "Day Planner", "Could not save the changes.");
        return;
    }

    reload();
    emit itemsChanged();
}

void DayListWidget::deleteItem()
{
    int id = selectedItemId();
    if (id == -1) {
        QMessageBox::information(this, "Day Planner", "Select an item to delete first.");
        return;
    }

    // FR-6: confirm before removing an item.
    Event event = m_events.findEvent(id);
    QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Delete Item", "Delete \"" + event.title() + "\"?");
    if (answer != QMessageBox::Yes) {
        return;
    }

    if (!m_events.removeEvent(id)) {
        QMessageBox::warning(this, "Day Planner", "Could not delete the item.");
        return;
    }

    reload();
    emit itemsChanged();
}

void DayListWidget::itemChecked(QListWidgetItem *item)
{
    int id = item->data(Qt::UserRole).toInt();
    bool done = (item->checkState() == Qt::Checked);

    if (!m_events.setCompleted(id, done)) {
        QMessageBox::warning(this, "Day Planner", "Could not save the change.");
    }

    // Redraw just this line so the overdue colour updates. Signals are
    // off while we change it, so this function isn't called again.
    m_list->blockSignals(true);
    showItem(item, m_events.findEvent(id));
    m_list->blockSignals(false);
}
