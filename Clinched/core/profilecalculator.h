#ifndef PROFILECALCULATOR_H
#define PROFILECALCULATOR_H

#include "models.h"

class ProfileCalculator
{
public:
    static double bmr(const Profile &profile);
    static double tdee(const Profile &profile);
    static double dailyTarget(const Profile &profile);
};

#endif // PROFILECALCULATOR_H