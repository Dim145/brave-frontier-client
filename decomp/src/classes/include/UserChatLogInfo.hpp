#pragma once
// UserChatLogInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserChatLogInfo : public cocos2d::CCObject {
public:
    UserChatLogInfo();
    ~UserChatLogInfo();
    void setLogId(int);
    int getLogId();
    void setLogDate(std::string);
    std::string getLogData();
    void setUserId(std::string);
    std::string getUserId();
    void setUserName(std::string);
    std::string getUserName();
    void setUnitId(std::string);
    std::string getUnitId();
    int getUnitImgType();
    void setUnitImgType(int);
    void setChatType(std::string);
    std::string getChatType();
    void setContent(std::string);
    std::string getContent();
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    std::string m_20;
    std::string m_38;
    std::string m_50;
    std::string m_68;
    int m_80;
    char _p84[0x4];
    std::string m_88;
    std::string m_a0;
};
