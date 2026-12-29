#pragma once
// BattleUseItemLogList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleUseItemLog;
class BattleUseItemLogList : public cocos2d::CCObject {
public:
    static BattleUseItemLogList* shared();
    BattleUseItemLogList();
    ~BattleUseItemLogList();
    void addObject(BattleUseItemLog*);
    void removeAllObjects();
    int getCount();
    void* getObject(int);
    void add(std::string);
    void addWithAmount(std::string, int);
    std::string getCsv();
    std::string getCsvForRaid();
    // members
    char _p15[0x3];
    void* m_18;
};
