#pragma once
// UserFontSetting: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
#include <string>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include "cocos2d.h"
#include "CCMutableArray.h"
#include "CCMutableDictionary.h"
#include <SafeInt.hpp>
class UserFontSetting : public cocos2d::CCObject {
public:
    static UserFontSetting* shared();
    UserFontSetting();
    void resetFont();
    ~UserFontSetting();
    std::string getDefaultFont();
    void setDefaultFont(std::string);
    std::string getActiveFont();
    void setActiveFont(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
};
