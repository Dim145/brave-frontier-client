#pragma once
// NpcUnitParse: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <UserUnitInfoBase.hpp>
class NpcUnitParse : public UserUnitInfoBase {
public:
    NpcUnitParse();
    ~NpcUnitParse();
    std::string getFriendMessage();
    void setFriendMessage(std::string);
    bool isHaveSuperBraveBurst();
    void setUnitImgType(int);
    int getUnitImgType();
    // members
    std::string m_250;
    int m_268;
};
