#include "datamanager.h"

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QStandardPaths>
#include <algorithm>
#include <QUuid>

namespace {

// The ONLY place that knows how a workout type is written in the files
WorkoutType typeFromString(const QString &text)
{
    return text == "strength" ? WorkoutType::Strength : WorkoutType::Timed;
}

QString typeToString(WorkoutType type)
{
    return type == WorkoutType::Strength ? "strength" : "timed";
}

Sex sexFromString(const QString &text)
{
    return text.toLower() == "female" ? Sex::Female : Sex::Male;
}

QString sexToString(Sex sex)
{
    return sex == Sex::Female ? "female" : "male";
}

Goal goalFromString(const QString &text)
{
    if (text == "bulk") return Goal::Bulk;
    else if (text == "cut") return Goal::Cut;
    return Goal::Maintain;
}

QString goalToString(Goal goal)
{
    switch (goal) {
    case Goal::Bulk:
        return "bulk";
    case Goal::Cut:
        return "cut";
    default:
        return "maintain";
    }
}

} // namespace

DataManager::DataManager(QObject *parent)
    : QObject{parent}
{
    // Assure the existence of the data folder
    const QString folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(folder);

    qDebug() << "Data folder:" << folder; // temporary: shows where the files are
    ensurePresetsFile();
}

// بتاخد بيانات الوجبة و تحولها لجيسون اوبجكت و تضيف عليه التاريخ و الساعة
// بتقرأ مصفوفة الوجبات القديمة من ملف الدايت و تضيف عليها الجديدة و تحفظهم و تبعت إشارة
// عشان التاب المهتم يحدث نفسه
void DataManager::addMeal(const QString &food, int grams, int calories)
{
    // Build the new record as a JSON object
    auto meal = newRecord();
    meal["food"] = food;
    meal["grams"] = grams;
    meal["calories"] = calories;

    // Save/Write everything back
    if (appendRecord("diet.json", meal))
        emit dataChanged(); // A signal to the other tabs that we have a new record
}

// بتقرأ كل الوجبات, تفلترهم, و ترجع قائمة بالوجبات اللي تاريخها يطابق اليوم المطلوب بس
QList<Meal> DataManager::mealsForDate(const QDate &date) const
{
    QList<Meal> result;

    const auto records = recordsForDate("diet.json", date);
    for (const auto &obj : records) {
        Meal meal;
        meal.id = obj["id"].toString();
        meal.date = date;
        meal.time = QTime::fromString(obj["time"].toString(), "HH:mm:ss");
        meal.food = obj["food"].toString();
        meal.grams = obj["grams"].toInt();
        meal.calories = obj["calories"].toInt();
        result.append(meal);
    }

    return result;
}

// بتجيب وجبات اليوم و تجمع سعراتهم و ترجع الاجمالي كرقم صحيح
int DataManager::caloriesForDate(const QDate &date) const
{
    const auto meals = mealsForDate(date);
    auto totalCalories = 0;
    for (const auto &meal : meals) {
        totalCalories+=meal.calories;
    }

    return totalCalories;
}

// بتقرأ ملف البريستس و تدخل على مصفوفة فوودز, تحول كل عنصر فيها لستراكت (الاسم و السعرات)
// و ترجعهم في قائمة عشان تابة الدايت تعرضهم
QList<Food> DataManager::foods() const
{
    QList<Food> result;

    const QJsonObject root = readDocument("presets.json").object();
    const QJsonArray foodArray = root["foods"].toArray();

    for (const QJsonValue &value : foodArray) {
        const auto obj = value.toObject();

        Food food;
        food.name = obj["name"].toString();
        food.calsPer100g = obj["cals_per_100g"].toInt();

        if (!food.name.isEmpty() && food.calsPer100g > 0)
            result.append(food);
    }

    // ترتيب الأكلات أبجدياً
    std::sort(result.begin(), result.end(), [] (const Food &a, const Food &b) {
        return a.name < b.name;
    });

    return result;
}

// The date and time inside `workout` are ignored: DataManager stamps the current ones
void DataManager::addWorkout(const Workout &workout)
{
    QJsonObject record = newRecord();
    record["workout"] = workout.name;
    record["type"] = typeToString(workout.type);
    record["intensity"] = workout.intensity;

    // Only write the fields that make sense for this type of workout
    if (workout.type == WorkoutType::Timed) {
            record["minutes"] = workout.minutes;
    } else {
        record["sets"] = workout.sets;
        record["reps"] = workout.reps;
        record["weightKg"] = workout.weightKg;
    }

    if (appendRecord("workouts.json", record))
        emit dataChanged();
}

QList<Workout> DataManager::workoutsForDate(const QDate &date) const
{
    QList<Workout> result;

    const auto records = recordsForDate("workouts.json", date);
    for (const auto &obj : records) {
        Workout workout;
        workout.id = obj["id"].toString();
        workout.date = date;
        workout.time = QTime::fromString(obj["time"].toString(), "HH:mm:ss");
        workout.name = obj["workout"].toString();
        workout.type = typeFromString(obj["type"].toString());
        workout.minutes = obj["minutes"].toInt();
        workout.sets = obj["sets"].toInt();
        workout.reps = obj["reps"].toInt();
        workout.weightKg = obj["weightKg"].toDouble();
        workout.intensity = obj["intensity"].toString();
        result.append(workout);
    }

    return result;
}

// بتحسب قد ايه اتمرننا في اليوم (بالدقايق) و ترجع الإجمالي كرقم صحيح
int DataManager::minutesForDate(const QDate &date) const
{
    const auto workouts = workoutsForDate(date);
    auto totalMinutes = 0;
    for (const auto &workoutDuration : workouts) {
        totalMinutes+=workoutDuration.minutes;
    }
    return totalMinutes;
}

QList<Exercise> DataManager::exercises() const
{
    QList<Exercise> result;

    const QJsonObject root = readDocument("presets.json").object();
    const QJsonArray exerciseArray = root["exercises"].toArray();

    for (const QJsonValue &value : exerciseArray) {
        const auto obj = value.toObject();

        Exercise exercise;
        exercise.name = obj["name"].toString();
        exercise.type = typeFromString(obj["type"].toString());

        if (!exercise.name.isEmpty())
            result.append(exercise);
    }

    return result;
}

bool DataManager::hasProfile() const
{
    const QJsonObject obj = readDocument("user_profile.json").object();
    // رجّع true فقط لو obj مش فاضي (!obj.isEmpty()) ويحتوي على مفتاح "weightKg"
    return !obj.isEmpty() && obj.contains("weightKg");
}

Profile DataManager::profile() const
{
    const QJsonObject obj = readDocument("user_profile.json").object();
    const Profile defaults; // القيم الافتراضية الآمنة لو الملف مش موجود أو مفتاح ناقص

    Profile result;

    // اقرأ كل حقل من obj مع تمرير القيمة الافتراضية من defaults:
    result.weightKg       = obj["weightKg"].toDouble(defaults.weightKg);
    result.heightCm       = obj["heightCm"].toDouble(defaults.heightCm);
    result.age            = obj["age"].toInt(defaults.age);
    result.sex            = sexFromString(obj["sex"].toString());
    result.activityFactor = obj["activityFactor"].toDouble(defaults.activityFactor);
    result.goal           = goalFromString(obj["goal"].toString());

    return result;
}

void DataManager::saveProfile(const Profile &profile)
{
    QJsonObject obj;

    obj["weightKg"] = profile.weightKg;
    obj["heightCm"] = profile.heightCm;
    obj["age"] = profile.age;
    obj["sex"] = sexToString(profile.sex);
    obj["goal"] = goalToString(profile.goal);
    obj["activityFactor"] = profile.activityFactor;

    if (writeDocument("user_profile.json", QJsonDocument(obj)))
        emit dataChanged();
}

// دالة مساعدة بترجع مسار أي ملف جوه فولدر بيانات التطبيق
QString DataManager::filePath(const QString &fileName) const
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + '/' + fileName;
}

// بتفتح أي ملف جيسون و تقرأ محتواه و ترجعه كدوكمنت و لو مفيش ملف ترجع مستند فاضي
QJsonDocument DataManager::readDocument(const QString &fileName) const
{
    QFile file(filePath(fileName));
    if (!file.open(QIODevice::ReadOnly)) {
        return QJsonDocument(); // No file yet = empty document
    }

    return QJsonDocument::fromJson(file.readAll()); // null document if damaged
}

// بتكتب أي دوكمنت في الملف باستخدام كيو سيف فايل
bool DataManager::writeDocument(const QString &fileName, const QJsonDocument &doc) const
{
    QSaveFile file(filePath(fileName));
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Couldn't open file: " << file.fileName();
        return false;
    }

    file.write(doc.toJson(QJsonDocument::Indented));
    return file.commit();
}

// A new record that already has today's date and the current time
QJsonObject DataManager::newRecord() const
{
    QJsonObject record;
    record["id"] = QUuid::createUuid().toString(QUuid::WithoutBraces);
    record["date"] = QDate::currentDate().toString(Qt::ISODate);
    record["time"] = QTime::currentTime().toString("HH:mm:ss");
    return record;
}

// Load the whole array, add the record at the end, save everything back
bool DataManager::appendRecord(const QString &fileName, const QJsonObject &record) const
{
    QJsonArray records = readDocument(fileName).array();
    records.append(record);
    return writeDocument(fileName, QJsonDocument(records));
}

// All the records of one day (the date filter lives in ONE place now)
QList<QJsonObject> DataManager::recordsForDate(const QString &fileName, const QDate &date) const
{
    QList<QJsonObject> result;

    const QJsonArray records = readDocument(fileName).array();
    for (const QJsonValue &value : records) {
        const QJsonObject obj = value.toObject();

        const QDate rowDate = QDate::fromString(obj["date"].toString(), Qt::ISODate);
        if (rowDate == date)
            result.append(obj);
    }
    return result;
}

bool DataManager::removeRecords(const QString &fileName, const QStringList &ids) const
{
    // لو مفيش اي دي يبقى مفيش حاجة نمسحها
    if (ids.isEmpty())
        return false;

    // بنقرأ الملف كله كأراي من الجيسون
    const QJsonArray records = readDocument(fileName).array();
    QJsonArray kept; // اراي هنحط فيه اللي هيفضل بعد المسح
    bool removedAny = false;

    // بنلف على كل وجبة في الملف
    for (const QJsonValue &value : records) {
        const QJsonObject obj = value.toObject();
        const QString id = obj["id"].toString(); // بنجيب الاي دي بتاع التسجيل (الريكورد)

        // لو الاي دي دا موجود في الليستة اللي جايه من الواجهة
        if (!id.isEmpty() && ids.contains(id)) {
            removedAny = true;
            continue; // بنتخطى العنصر و مش هنضيفه ل kept
        }

        kept.append(obj); // لو مش موجود بنحتفظ بيه
    }

    if (!removedAny)
        return false; // لو مفيش حاجة اتمسحت مفيش تغيير

    // بنكتب الملف من جديد بالعناصر اللي فضلت
    return writeDocument(fileName, QJsonDocument(kept));
}

void DataManager::deleteMeals(const QStringList &ids)
{
    // بنمسح من ملف الدايت, لو نجحنا بنبعت اشارة لكل التابات ان الداتا اتغيرت
    if (removeRecords("diet.json", ids))
        emit dataChanged();
}

void DataManager::deleteWorkouts(const QStringList &ids)
{
    if (removeRecords("workouts.json", ids))
        emit dataChanged();
}

// بتشيك لو ملف البريسيتس مش موجود, بتنسخه و بتفك عنه وضع الفراءة فقط عشان أعدل فيه
void DataManager::ensurePresetsFile() const
{
    const QString target = filePath("presets.json");
    if (QFile::exists(target)) return; // keep the user's own copy

    if (!QFile::copy(":/resources/presets.json", target)) {
        qWarning() << "Couldn't create" << target;
        return;
    }

    // Files copied out of a Qt resources are read-only, so make it writable
    QFile::setPermissions(target, QFile::ReadOwner | QFile::WriteOwner);
}