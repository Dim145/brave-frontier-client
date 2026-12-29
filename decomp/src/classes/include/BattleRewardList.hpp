#pragma once
// BattleRewardList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleReward;
class BattleRewardList : public cocos2d::CCObject {
public:
    static BattleRewardList* shared();
    BattleRewardList();
    ~BattleRewardList();
    void addObject(BattleReward*);
    void removeAllObjects();
    void* getCount();
    void* getObject(int);
    void addItem(std::string);
    void addUnit(std::string, int);
    void addUnit(std::string, int, int, std::string);
    bool existUnit(std::string);
    void* getItemList();
    void* getUnitList();
    void* getRewardPoint();
    void setKarma(int);
    void incKarma(int);
    void setZel(int);
    void incZel(int);
    int getKarma();
    int getZel();
    int getUnitCount();
    int getItemCount();
    void clearItemList();
    void clearUnitList();
    void setSendZel(int);
    void incSendZel(int);
    int getSendZel();
    void incSendKarma(int);
    int getSendKarma();
    void setSendKarma(int);
    std::string getCheatInfo();
    std::string getItemCsv();
    std::string getUnitCsv();
    // members
    char _p15[0x3];
    void* m_18;
};
