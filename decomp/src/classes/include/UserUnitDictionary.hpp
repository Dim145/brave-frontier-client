#pragma once
// UserUnitDictionary: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitDictionary : public cocos2d::CCObject {
public:
    UserUnitDictionary();
    ~UserUnitDictionary();
    std::string getUserID();
    void setUserID(std::string);
    void incUserID(std::string);
    std::string getUnitID();
    void setUnitID(std::string);
    void incUnitID(std::string);
    int getImgTypeFlg();
    void setImgTypeFlg(int);
    int getUnitCacheClear();
    void setUnitCacheClear(bool);
    int getUnitImgType();
    void setUnitImgType(int);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    int m_48;
    int m_4c;
    bool m_50;
};
