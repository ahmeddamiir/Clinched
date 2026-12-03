#ifndef PROFILEDIALOG_H
#define PROFILEDIALOG_H

#include "models.h"

#include <QDialog>

class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QSpinBox;

class ProfileDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ProfileDialog(const Profile &initial, QWidget *parent = nullptr);
    Profile profile() const;

private slots:
    void updateTarget();
    void updateBmrTdee();

private:
    QDoubleSpinBox *m_weightSpin;
    QDoubleSpinBox *m_heightSpin;
    QSpinBox *m_ageSpin;
    QComboBox *m_sexCombo;
    QComboBox *m_activityCombo;
    QComboBox *m_goalCombo;
    QLabel *m_BmrTdeeLabel;
    QLabel *m_targetLabel;
};

#endif // PROFILEDIALOG_H