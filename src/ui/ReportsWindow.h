// ------------------------------------------------------------
// ReportsWindow.h
// Shows totals for a date range (per category, per week, per
// type, busiest day) and can save them as a CSV file.
// ------------------------------------------------------------
#ifndef REPORTSWINDOW_H
#define REPORTSWINDOW_H

#include <QDialog>
#include <QMap>

#include "data/EventRepository.h"
#include "reports/ReportBuilder.h"

class QComboBox;
class QDateEdit;
class QLabel;
class QTableWidget;

class ReportsWindow : public QDialog
{
    Q_OBJECT

public:
    ReportsWindow(EventRepository &events, int userId, QWidget *parent = nullptr);

private slots:
    void rangeChosen();
    void showReport();
    void exportCsv();

private:
    QTableWidget *makeTable(const QString &firstColumn);
    void fillTable(QTableWidget *table, const QStringList &names, const QList<int> &counts);
    ReportBuilder buildReport();

    EventRepository &m_events;
    int m_userId;

    QComboBox *m_rangeBox;
    QDateEdit *m_fromEdit;
    QDateEdit *m_toEdit;
    QLabel *m_summaryLabel;
    QTableWidget *m_categoryTable;
    QTableWidget *m_weekTable;
    QTableWidget *m_typeTable;
};

#endif // REPORTSWINDOW_H
