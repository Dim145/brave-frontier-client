#pragma once
// UnitEvoCatalystCommentMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UnitEvoCatalystCommentMst : public cocos2d::CCObject {
public:
    UnitEvoCatalystCommentMst();
    ~UnitEvoCatalystCommentMst();
    std::string getTypeID();
    void setTypeID(std::string);
    std::string getTargetID();
    void setTargetID(std::string);
    std::string getComment();
    void setComment(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    std::string m_48;
};
