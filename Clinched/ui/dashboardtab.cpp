#include "dashboardtab.h"
#include "datamanager.h"
#include "profilecalculator.h"
#include "widgets/metriccard.h"

#include <QDate>
#include <QGridLayout>
#include <QLabel>
#include <QVBoxLayout>

DashboardTab::DashboardTab(DataManager *dataManager, QWidget *parent)
    : QWidget{parent}
    , m_data{dataManager}
{
    // ---- Header date label ----
    m_dateLabel = new QLabel;
    QFont dateFont = m_dateLabel->font();
    dateFont.setPointSize(16);
    dateFont.setBold(true);
    m_dateLabel->setFont(dateFont);

    // ---- Four metric cards (2x2 grid) ----
    m_targetCard = new MetricCard("Daily Target");
    m_consumedCard = new MetricCard("Consumed Today");
    m_remainingCard = new MetricCard("Remaining");
    m_trainingCard = new MetricCard("Training Today");

    auto *grid = new QGridLayout;
    grid->addWidget(m_targetCard, 0, 0);
    grid->addWidget(m_consumedCard, 0, 1);
    grid->addWidget(m_remainingCard, 1, 0);
    grid->addWidget(m_trainingCard, 1, 1);

    // ---- Main layout ----
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_dateLabel);
    mainLayout->addLayout(grid);
    mainLayout->addStretch();

    // ---- React to data changes & initialize ----
    if (m_data) {
        connect(m_data, &DataManager::dataChanged, this, &DashboardTab::refresh);
    }

    refresh();
}

void DashboardTab::refresh()
{
    const QDate today = QDate::currentDate();
    m_dateLabel->setText(today.toString("dddd, MMM d, yyyy"));

    const int consumed = m_data ? m_data->caloriesForDate(today) : 0;
    const int minutes = m_data ? m_data->minutesForDate(today) : 0;
    const int workoutsCount = m_data ? m_data->workoutsForDate(today).size() : 0;

    m_consumedCard->setValue(QString("%1 kcal").arg(consumed));
    m_consumedCard->setNote("");

    m_trainingCard->setValue(QString("%1 min").arg(minutes));
    m_trainingCard->setNote(
        QString("%1 %2").arg(workoutsCount).arg(workoutsCount == 1 ? "workout" : "workouts"));

    if (m_data && m_data->hasProfile()) {
        const int target = qRound(ProfileCalculator::dailyTarget(m_data->profile()));
        const int remaining = target - consumed;

        m_targetCard->setValue(QString("%1 kcal").arg(target));
        m_targetCard->setNote("from your profile");

        m_remainingCard->setValue(QString("%1 kcal").arg(remaining));
        if (remaining < 0) {
            m_remainingCard->setNote("over target");
            m_remainingCard->setOverTarget(true);
        } else {
            m_remainingCard->setNote("left to eat");
            m_remainingCard->setOverTarget(false);
        }
    } else {
        m_targetCard->setValue("—");
        m_targetCard->setNote("Set up your profile (Ctrl+P)");

        m_remainingCard->setValue("—");
        m_remainingCard->setNote("");
    }
}