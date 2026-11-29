#include "profilecalculator.h"

double ProfileCalculator::bmr(const Profile &profile)
{
    const double s = profile.sex == Sex::Male ? 5.0 : 161.0;

    // Mifflin-St Jeor معادلة:
    return
        10 * profile.weightKg + 6.25 * profile.heightCm - 5 * profile.age + s;
}

double ProfileCalculator::tdee(const Profile &profile)
{
    return bmr(profile) * profile.activityFactor;
}

double ProfileCalculator::dailyTarget(const Profile &profile)
{
    const auto maintenance = tdee(profile);

    switch (profile.goal) {
    case Goal::Bulk:
        return maintenance + 400;

    case Goal::Cut:
        return maintenance - 500;

    default:
        case Goal::Maintain:
            return maintenance;
    }
}