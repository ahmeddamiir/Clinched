#include "diettab.h"
#include "datamanager.h"
#include "widgets/datebar.h"

#include <QDate>
#include <QComboBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>

DietTab::DietTab(DataManager *dataManager, QWidget *parent)
    : QWidget{parent}, m_data(dataManager)
{
    m_foods = m_data->foods();
    buildUi();
}

// بترسم كل عناصر التاب: العنوان, قائمة اختيار الاكل, الخانات.. كل حاجة
void DietTab::buildUi()
{
    // ---- Create the widgets ----
    auto *title = new QLabel("Insert a meal");
    QFont titleFont = title->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    title->setFont(titleFont);

    m_foodCombo = new QComboBox;
    for (const Food &food : std::as_const(m_foods))
        m_foodCombo->addItem(food.name);

    m_gramsSpin = new QSpinBox;
    m_gramsSpin->setRange(0, 5000);
    m_gramsSpin->setSuffix(" g");

    m_previewLabel = new QLabel;
    m_addButton = new QPushButton("Add Meal");
    m_totalLabel = new QLabel;

    m_deleteButton = new QPushButton("Delete Selected");
    m_deleteButton->setEnabled(false);

    m_table = new QTableWidget(0, 4);
    m_table->setHorizontalHeaderLabels({"Time", "Food", "Grams", "Calories"});
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->verticalHeader()->setVisible(false);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::ExtendedSelection);

    // ---- Arrange them in the layouts ----
    auto *inputRow = new QHBoxLayout;
    inputRow->addWidget(m_foodCombo, 1); // stretch = 1: takes the extra width
    inputRow->addWidget(m_gramsSpin);

    m_dateBar = new DateBar();

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(title);
    mainLayout->addLayout(inputRow);
    mainLayout->addWidget(m_previewLabel);
    mainLayout->addWidget(m_addButton, 0, Qt::AlignLeft);
    mainLayout->addWidget(m_dateBar);
    mainLayout->addWidget(m_totalLabel);
    mainLayout->addWidget(m_table);
    mainLayout->addWidget(m_deleteButton, 0, Qt::AlignLeft);

    // ---- Connect Signals to slots ----
    connect(m_foodCombo, &QComboBox::currentIndexChanged, this, &DietTab::updatePreview);
    connect(m_gramsSpin, &QSpinBox::valueChanged, this, &DietTab::updatePreview);
    connect(m_addButton, &QPushButton::clicked, this, &DietTab::addMeal);
    connect(m_dateBar, &DateBar::dateChanged, this, &DietTab::refreshMeals);
    connect(m_dateBar, &DateBar::dateChanged, this, &DietTab::updatePreview);
    connect(m_data, &DataManager::dataChanged, this, &DietTab::refreshMeals);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &DietTab::updateDeleteButton);
    connect(m_deleteButton, &QPushButton::clicked, this, &DietTab::deleteSelected);

    // ---- Initial state ----
    updatePreview();
    refreshMeals();
    updateDeleteButton();
}

// دالة حساب السعرات للأكلة
int DietTab::caloriesFor(int foodIndex, int grams) const
{
    if (foodIndex < 0 || foodIndex >= m_foods.size())
        return 0; // no foods loaded

    const Food &food = m_foods.at(foodIndex);
    return qRound(grams * food.calsPer100g / 100.0);
}

// بتحدث تزامنياً و تلقائيا الكالوريز كل ما تغير الجرامات و بتقفل زرار اضافة الوجبة لو مفيش جرامات
void DietTab::updatePreview()
{
    const int grams = m_gramsSpin->value();
    const int cals = caloriesFor(m_foodCombo->currentIndex(), grams);
    const bool isToday = (m_dateBar->date() == QDate::currentDate());

    m_previewLabel->setText(QString("Calories: %1 kcal").arg(cals));
    m_addButton->setEnabled(grams > 0 && !m_foods.isEmpty() && isToday);

    if (!isToday) {
        m_previewLabel->setText("Switch to today to add meals");
        return;
    }
}

// بتجمع اسم الاكلة و الجرامات و سعراتها و تبعتها ل m_data
// بعدين تصفر الجرامات
void DietTab::addMeal()
{
    const QString name = m_foodCombo->currentText();
    const int grams = m_gramsSpin->value();
    const int cals = caloriesFor(m_foodCombo->currentIndex(), grams);

    m_data->addMeal(name, grams, cals);
    m_gramsSpin->setValue(0);
}

// بتشتغل تلقائيا أول ما البرنامج يفتح و تلقائياً كل ما داتامانجر يبعت اشارة ان الداتا اتغيرت
// بتمسح الجدول, تجيب وجبات اليوم المختار, و تلف عليهم بالعكس عشان تعرف احدث وجبة الاول و ترسم كل صف
// و تحسب إجمالي سعرات اليوم
void DietTab::refreshMeals()
{
    const QList<Meal> meals = m_data->mealsForDate(m_dateBar->date());

    m_table->setRowCount(0);

    // Newest meals always on top
    for (int i = meals.count()-1; i >= 0; i--) {
        appendMealRecord(meals[i]);
    }

    const int totalCalories = m_data->caloriesForDate(m_dateBar->date());
    m_totalLabel->setText(QString("Total for %1: %2 kcal")
                          .arg(m_dateBar->date().toString("dd-MM-yyyy"))
                          .arg(totalCalories));

    updateDeleteButton();
}

// دالة مساعدة بتضيف صف جديد في m_table
// و تعبئ خلاياه الأربعة, الوقت, اسم الأكلة, الجرامات, السعرات
void DietTab::appendMealRecord(const Meal &meal)
{
    const int row = m_table->rowCount();
    m_table->insertRow(row);

    auto *timeItem = new QTableWidgetItem(meal.time.toString("HH:mm"));
    timeItem->setData(Qt::UserRole, meal.id);

    m_table->setItem(row, 0, timeItem);
    m_table->setItem(row, 1, new QTableWidgetItem(meal.food));
    m_table->setItem(row, 2, new QTableWidgetItem(QString::number(meal.grams)));
    m_table->setItem(row, 3, new QTableWidgetItem(QString::number(meal.calories)));
}

void DietTab::updateDeleteButton()
{
    m_deleteButton->setEnabled(m_table->selectionModel()->hasSelection());
}

void DietTab::deleteSelected()
{
    // 1. بنجيب كل الصفوف اللي المستخدم عامل عليها تحديد
    const QModelIndexList rows = m_table->selectionModel()->selectedRows();
    QStringList ids;
    ids.reserve(rows.size());

    // 2. بنلف على الصفوف دي وناخد الـ ID بتاع كل وجبة
    for (const QModelIndex &index : rows) {
        QTableWidgetItem *item = m_table->item(index.row(), 0); // العمود الأول (الوقت)
        if (item) {
            const QString id = item->data(Qt::UserRole).toString(); // مخزن الاي دي في يوزر رول
            if (!id.isEmpty())
                ids << id; // بنضيفة لليسته
        }
    }

    if (ids.isEmpty())
        return; // اخرج لو مفيش حاجة متحددة

    // تأكيد مالمستخدم
    const auto reply = QMessageBox::question(this, "Delete", QString("Delete %1 meal(s)?").arg(ids.size()));

    if (reply != QMessageBox::Yes)
        return;

    // لو وافق بنبعت للمدير ايديهات الريكوردز
    m_data->deleteMeals(ids);
}