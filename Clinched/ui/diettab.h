#ifndef DIETTAB_H
#define DIETTAB_H

#include "models.h"

#include <QList>
#include <QString>
#include <QWidget>

class QComboBox;
class QLabel;
class QPushButton;
class QSpinBox;
class QTableWidget;
class DataManager;
class DateBar;

class DietTab : public QWidget
{
    Q_OBJECT

public:
    explicit DietTab(DataManager *dataManager, QWidget *parent = nullptr);

private slots:
    void updatePreview(); // recalculates the live calories label
    void addMeal(); // adds the current selection to the DataManager
    void refreshMeals(); // reloads today's meals into the table
    void deleteSelected();
    void updateDeleteButton();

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
QPushButton *m_deleteButton;
QLabel *m_totalLabel;
QTableWidget *m_table;
DateBar *m_dateBar;

};

#endif // DIETTAB_H