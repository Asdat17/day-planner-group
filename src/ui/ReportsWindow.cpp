// ------------------------------------------------------------
// ReportsWindow.cpp
// Implementation of the Reports window.
// ------------------------------------------------------------
#include "ReportsWindow.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTextStream>
#include <QVBoxLayout>

#include "settings/AppSettings.h"

ReportsWindow::ReportsWindow(EventRepository &events, int userId, QWidget *parent)
    : QDialog(parent), m_events(events), m_userId(userId)
{
    setWindowTitle("Reports");
    resize(700, 500);

    // Date range row.
    m_rangeBox = new QComboBox(this);
    m_rangeBox->addItem("This Week");
    m_rangeBox->addItem("This Month");
    m_rangeBox->addItem("Custom");

    m_fromEdit = new QDateEdit(this);
    m_fromEdit->setCalendarPopup(true);
    m_fromEdit->setDisplayFormat("MMM d, yyyy");
    m_toEdit = new QDateEdit(this);
    m_toEdit->setCalendarPopup(true);
    m_toEdit->setDisplayFormat("MMM d, yyyy");

    QHBoxLayout *rangeRow = new QHBoxLayout();
    rangeRow->addWidget(new QLabel("Show:", this));
    rangeRow->addWidget(m_rangeBox);
    rangeRow->addWidget(new QLabel("From:", this));
    rangeRow->addWidget(m_fromEdit);
    rangeRow->addWidget(new QLabel("To:", this));
    rangeRow->addWidget(m_toEdit);
    rangeRow->addStretch();

    m_summaryLabel = new QLabel(this);

    // Three tables side by side.
    m_categoryTable = makeTable("Category");
    m_weekTable = makeTable("Week of");
    m_typeTable = makeTable("Type");

    QGridLayout *tables = new QGridLayout();
    tables->addWidget(new QLabel("<b>By category</b>", this), 0, 0);
    tables->addWidget(new QLabel("<b>By week</b>", this), 0, 1);
    tables->addWidget(new QLabel("<b>By type</b>", this), 0, 2);
    tables->addWidget(m_categoryTable, 1, 0);
    tables->addWidget(m_weekTable, 1, 1);
    tables->addWidget(m_typeTable, 1, 2);

    QPushButton *exportButton = new QPushButton("Export CSV...", this);
    QPushButton *closeButton = new QPushButton("Close", this);

    QHBoxLayout *buttons = new QHBoxLayout();
    buttons->addStretch();
    buttons->addWidget(exportButton);
    buttons->addWidget(closeButton);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(rangeRow);
    layout->addWidget(m_summaryLabel);
    layout->addLayout(tables, 1);
    layout->addLayout(buttons);

    connect(m_rangeBox, &QComboBox::currentIndexChanged, this, &ReportsWindow::rangeChosen);
    connect(m_fromEdit, &QDateEdit::dateChanged, this, &ReportsWindow::showReport);
    connect(m_toEdit, &QDateEdit::dateChanged, this, &ReportsWindow::showReport);
    connect(exportButton, &QPushButton::clicked, this, &ReportsWindow::exportCsv);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);

    rangeChosen();
}

QTableWidget *ReportsWindow::makeTable(const QString &firstColumn)
{
    QTableWidget *table = new QTableWidget(0, 2, this);
    table->setHorizontalHeaderLabels({firstColumn, "Items"});
    table->horizontalHeader()->setStretchLastSection(true);
    table->verticalHeader()->setVisible(false);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    return table;
}

void ReportsWindow::rangeChosen()
{
    QDate today = QDate::currentDate();
    int choice = m_rangeBox->currentIndex();

    // Turn off signals so setting both dates only redraws once.
    m_fromEdit->blockSignals(true);
    m_toEdit->blockSignals(true);

    if (choice == 0) {
        // This week, starting on the day picked in Settings.
        QDate start = ReportBuilder::weekStart(today, AppSettings::firstDayOfWeek());
        m_fromEdit->setDate(start);
        m_toEdit->setDate(start.addDays(6));
    } else if (choice == 1) {
        QDate first(today.year(), today.month(), 1);
        m_fromEdit->setDate(first);
        m_toEdit->setDate(first.addMonths(1).addDays(-1));
    }

    m_fromEdit->blockSignals(false);
    m_toEdit->blockSignals(false);

    // The date boxes can only be changed for a custom range.
    bool custom = (choice == 2);
    m_fromEdit->setEnabled(custom);
    m_toEdit->setEnabled(custom);

    showReport();
}

ReportBuilder ReportsWindow::buildReport()
{
    // "To" includes the whole last day, so stop at midnight after it.
    QDateTime from(m_fromEdit->date(), QTime(0, 0));
    QDateTime to(m_toEdit->date().addDays(1), QTime(0, 0));
    QList<Event> events = m_events.eventsInRange(m_userId, from, to);
    return ReportBuilder(events, AppSettings::firstDayOfWeek());
}

void ReportsWindow::showReport()
{
    if (m_toEdit->date() < m_fromEdit->date()) {
        m_summaryLabel->setText("The \"To\" date must be on or after the \"From\" date.");
        fillTable(m_categoryTable, {}, {});
        fillTable(m_weekTable, {}, {});
        fillTable(m_typeTable, {}, {});
        return;
    }

    ReportBuilder report = buildReport();

    QString summary = "Total: " + QString::number(report.totalCount())
                      + "     Done: " + QString::number(report.completedCount())
                      + "     Not done: "
                      + QString::number(report.totalCount() - report.completedCount());

    QDate busiest = report.busiestDay();
    if (busiest.isValid()) {
        summary += "     Busiest day: " + busiest.toString("ddd, MMM d") + " ("
                   + QString::number(report.countOnDay(busiest)) + " items)";
    }
    m_summaryLabel->setText(summary);

    QMap<QString, int> categories = report.countByCategory();
    fillTable(m_categoryTable, categories.keys(), categories.values());

    QMap<QString, int> types = report.countByType();
    fillTable(m_typeTable, types.keys(), types.values());

    // Week keys are dates, so turn them into text first.
    QMap<QDate, int> weeks = report.countByWeek();
    QStringList weekNames;
    for (const QDate &week : weeks.keys()) {
        weekNames.append(week.toString("MMM d, yyyy"));
    }
    fillTable(m_weekTable, weekNames, weeks.values());
}

void ReportsWindow::fillTable(QTableWidget *table, const QStringList &names,
                              const QList<int> &counts)
{
    table->setRowCount(names.size());
    for (int row = 0; row < names.size(); row++) {
        table->setItem(row, 0, new QTableWidgetItem(names[row]));
        table->setItem(row, 1, new QTableWidgetItem(QString::number(counts[row])));
    }
}

void ReportsWindow::exportCsv()
{
    QString fileName = QFileDialog::getSaveFileName(
        this, "Export Report", QDir::homePath() + "/day-planner-report.csv",
        "CSV files (*.csv)");
    if (fileName.isEmpty()) {
        return; // cancelled
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Day Planner", "Could not save the file.");
        return;
    }

    QTextStream out(&file);
    out << buildReport().toCsv();
    file.close();

    QMessageBox::information(this, "Day Planner", "Report saved to:\n" + fileName);
}
