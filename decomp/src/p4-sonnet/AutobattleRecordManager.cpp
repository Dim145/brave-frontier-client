#include <string>
#include "cocos2d.h"

class CommonUtils
{
public:
    static std::string IntToString(int conv);
};

class SaveUtils
{
public:
    static void saveUserDefaults(std::string key, std::string value);
};

class AutobattleRecordManager : public cocos2d::CCObject
{
public:
    void saveAutoBattleTimes();

private:
    char m_pad[0x130 - 0x18];
    int m_times[3];   // 0x130
    int m_counts[3];  // 0x13c
};

void AutobattleRecordManager::saveAutoBattleTimes()
{
    std::string str;
    for (int i = 0; i < 3; i++) {
        str += CommonUtils::IntToString(m_times[i]) + ";" + CommonUtils::IntToString(m_counts[i]) + ";";
    }
    SaveUtils::saveUserDefaults("AUTOBATTLE_TIMES_FLG", str);
}
