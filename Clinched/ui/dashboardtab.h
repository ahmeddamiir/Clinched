#ifndef DASHBOARDTAB_H
#define DASHBOARDTAB_H

#include <QWidget>

class QLabel;
class DataManager;
class MetricCard;

class DashboardTab : public QWidget
{
    Q_OBJECT

public:
    explicit DashboardTab(DataManager *dataManager, QWidget *parent = nullptr);

public slots:
    void refresh();

private:
    DataManager *m_data;
    QLabel *m_dateLabel;
    MetricCard *m_targetCard;
    MetricCard *m_consumedCard;
    MetricCard *m_remainingCard;
    MetricCard *m_trainingCard;
};

#endif // DASHBOARDTAB_H