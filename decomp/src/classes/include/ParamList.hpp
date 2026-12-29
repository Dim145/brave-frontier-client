#pragma once
// ParamList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ParamList : public cocos2d::CCObject {
public:
    virtual ~ParamList();
    static ParamList* shared();
    ParamList();
    void removeAllObjects();
    int getCount();
    void setValue(std::string, int);
    void setValue(std::string, cocos2d::CCString*);
    void setValue(std::string, std::string);
    std::string getValue(std::string);
    std::string allKeys();
    // members
    char _p15[0x3];
    void* m_18;
};
