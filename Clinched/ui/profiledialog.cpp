#include "profiledialog.h"
#include "profilecalculator.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>
#include <QVBoxLayout>

ProfileDialog::ProfileDialog(const Profile &initial, QWidget *parent)
    : QDialog{parent}
{
    setWindowTitle("Profile");

    // ---- Create widgets ----
    m_weightSpin = new QDoubleSpinBox;
    m_weightSpin->setRange(30.0, 300.0);
    m_weightSpin->setDecimals(1);
    m_weightSpin->setSuffix(" kg");

    m_heightSpin = new QDoubleSpinBox;
    m_heightSpin->setRange(100.0, 250.0);
    m_heightSpin->setDecimals(1);
    m_heightSpin->setSuffix(" cm");

    m_ageSpin = new QSpinBox;
    m_ageSpin->setRange(10, 100);
    m_ageSpin->setSuffix(" yrs");

    m_sexCombo = new QComboBox;
    m_sexCombo->addItem("Male", static_cast<int>(Sex::Male));
    m_sexCombo->addItem("Female", static_cast<int>(Sex::Female));

    m_activityCombo = new QComboBox;
    m_activityCombo->addItem("Sedentary (desk job, no exercise)", 1.2);
    m_activityCombo->addItem("Light (1-3 workouts/week)", 1.375);
    m_activityCombo->addItem("Moderate (3-5 workouts/week)", 1.55);
    m_activityCombo->addItem("Very active (6-7 workouts/week)", 1.725);

    m_goalCombo = new QComboBox;
    m_goalCombo->addItem("Cut (-500 kcal)", static_cast<int>(Goal::Cut));
    m_goalCombo->addItem("Maintain (0 kcal)", static_cast<int>(Goal::Maintain));
    m_goalCombo->addItem("Bulk (+400 kcal)", static_cast<int>(Goal::Bulk));

    m_targetLabel = new QLabel;
    QFont targetFont = m_targetLabel->font();
    targetFont.setBold(true);
    m_targetLabel->setFont(targetFont);

    m_BmrTdeeLabel = new QLabel;
    auto infoFont = m_BmrTdeeLabel->font();
    infoFont.setPointSize(qMax(8, infoFont.pointSize() - 1));
    m_BmrTdeeLabel->setFont(infoFont);
    m_BmrTdeeLabel->setStyleSheet("color: gray;");

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);

    // ---- Layouts ----
    auto *form = new QFormLayout;
    form->addRow("Weight:", m_weightSpin);
    form->addRow("Height:", m_heightSpin);
    form->addRow("Age:", m_ageSpin);
    form->addRow("Sex:", m_sexCombo);
    form->addRow("Activity:", m_activityCombo);
    form->addRow("Goal:", m_goalCombo);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(form);
    mainLayout->addWidget(m_targetLabel);
    mainLayout->addWidget(m_BmrTdeeLabel);
    mainLayout->addWidget(buttons);

    // ---- Populate widgets from `initial` ----
    m_weightSpin->setValue(initial.weightKg);
    m_heightSpin->setValue(initial.heightCm);
    m_ageSpin->setValue(initial.age);

    const int sexIndex = m_sexCombo->findData(static_cast<int>(initial.sex));
    if (sexIndex >= 0) m_sexCombo->setCurrentIndex(sexIndex);

    const int activityIndex = m_activityCombo->findData(initial.activityFactor);
    if (activityIndex >= 0) m_activityCombo->setCurrentIndex(activityIndex);

    const int goalIndex = m_goalCombo->findData(static_cast<int>(initial.goal));
    if (goalIndex >= 0) m_goalCombo->setCurrentIndex(goalIndex);

    // ---- Connect signals ----
    connect(m_weightSpin, &QDoubleSpinBox::valueChanged, this, &ProfileDialog::updateTarget);
    connect(m_heightSpin, &QDoubleSpinBox::valueChanged, this, &ProfileDialog::updateTarget);
    connect(m_ageSpin, &QSpinBox::valueChanged, this, &ProfileDialog::updateTarget);
    connect(m_sexCombo, &QComboBox::currentIndexChanged, this, &ProfileDialog::updateTarget);
    connect(m_activityCombo, &QComboBox::currentIndexChanged, this, &ProfileDialog::updateTarget);
    connect(m_goalCombo, &QComboBox::currentIndexChanged, this, &ProfileDialog::updateTarget);

    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    // ---- Initial target calculation ----
    updateTarget();
}

Profile ProfileDialog::profile() const
{
    Profile p;
    // ---- Read current values from widgets into `p` ----
    p.weightKg = m_weightSpin->value();
    p.heightCm = m_heightSpin->value();
    p.age = m_ageSpin->value();

    p.activityFactor = m_activityCombo->currentData().toDouble();
    p.sex = static_cast<Sex>(m_sexCombo->currentData().toInt());
    p.goal = static_cast<Goal>(m_goalCombo->currentData().toInt());

    return p;
}

void ProfileDialog::updateTarget()
{
    // ---- Calculate and display live target ----
    const Profile p = profile();

    const double bmr = ProfileCalculator::bmr(p);
    const double tdee = ProfileCalculator::tdee(p);
    const double target = ProfileCalculator::dailyTarget(p);

    m_targetLabel->setText(QString("Daily target: %1 kcal").arg(qRound(target)));
    m_BmrTdeeLabel->setText(QString("BMR: %1 kcal | TDEE: %2 kcal").arg(qRound(bmr)).arg(qRound(tdee)));
}

void ProfileDialog::updateBmrTdee()
{

    // ---- Calculate and display live bmr & tdee ----
    const double bmr = ProfileCalculator::bmr(profile());
    const double tdee = ProfileCalculator::tdee(profile());

    m_BmrTdeeLabel->setText(QString("BMR: %1 kcal | TDEE: %2").arg(qRound(bmr)).arg(qRound(tdee)));
}
