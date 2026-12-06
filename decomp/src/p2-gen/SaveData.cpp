#include <stdlib.h>

#include <string>

class SaveUtils
{
public:
    static const char *loadUserDefaults(std::string key);
};

class SaveData
{
public:
    static long getCAWeeklyResetTime();
};

long SaveData::getCAWeeklyResetTime()
{
    const char *value = SaveUtils::loadUserDefaults("CA_SaveData_WeeklyResetTime");
    if (value == NULL)
        return 0;
    return atol(value);
}
