#ifndef DIETTAB_H
#define DIETTAB_H

#include "models.h"

#include <QList>
#include <QString>
#include <QWidget>
#include <QDateEdit>

class QComboBox;
class QLabel;
class QPushButton;
class QSpinBox;
class QTableWidget;
class DataManager;

class DietTab : public QWidget
{
    Q_OBJECT

public:
    explicit DietTab(DataManager *dataManager, QWidget *parent = nullptr);

private slots:
    void updatePreview(); // recalculates the live calories label
    void addMeal(); // adds the current selection to the DataManager
    void refreshMeals(); // reloads today's meals into the table

private:
    void buildUi();
    void appendMealRecord(const Meal &meal);
    int caloriesFor(int foodIndex, int grams) const;

DataManager *m_data;
QList<Food> m_foods;

QComboBox *m_foodCombo;
QSpinBox *m_gramsSpin;
QLabel *m_previewLabel;
QPushButton *m_addButton;
QLabel *m_totalLabel;
QTableWidget *m_table;
QDateEdit *m_dateEdit;
QPushButton *m_todayButton;

};

#endif // DIETTAB_H