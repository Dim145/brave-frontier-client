#pragma once
// BattleItemList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleItem;
class BattleParty;
class BattleUnit;
class BattleItemList : public cocos2d::CCObject {
public:
    static BattleItemList* shared();
    BattleItemList();
    ~BattleItemList();
    void setBattleCrystal(int, BattleUnit*);
    void setBattleCrystal(int, cocos2d::CCRect, BattleParty*, bool);
    cocos2d::CCRect getUnitRect(BattleUnit*);
    int getMaxBattleCrystalDispCnt();
    void addObject(BattleItem*);
    void setHeartCrystal(int, BattleUnit*);
    long long setHeartCrystal(int, cocos2d::CCRect, BattleParty*, bool);
    int getMaxHeartCrystalDispCnt();
    void setMaterial(int, BattleUnit*, std::string);
    void setMaterial(int, cocos2d::CCRect, std::string);
    void setZel(int, BattleUnit*, int);
    void setZel(int, cocos2d::CCRect, int, bool);
    int getMaxZelDispCnt();
    void setScoreCrystal(int, BattleUnit*, int);
    void setScoreCrystal(int, cocos2d::CCRect, int, bool);
    int getMaxScoreCrystalDispCnt();
    void setMinigameScoreCrystal(int, BattleUnit*, BattleUnit*, int);
    void setMinigameHeartCrystal(int, BattleUnit*, BattleUnit*);
    void setMinigameDarkCrystal(int, BattleUnit*, BattleUnit*);
    void setKarma(int, BattleUnit*, int);
    void setKarma(int, cocos2d::CCRect, int, bool);
    int getMaxKarmaDispCnt();
    void setUnit(int, BattleUnit*, std::string, int, int, std::string);
    void setUnit(int, cocos2d::CCRect, std::string, int, int, std::string);
    void setMultiObject(int, int, BattleUnit*, int);
    void* getItemList();
    void removeObject(BattleItem*);
    void removeAllObjects();
    int getCount();
    void getAll();
    int getMoveCount();
    void update();
    bool isBattleCrystal(BattleItem*);
    bool isScoreCrystal(BattleItem*);
    bool isHeartCrystal(BattleItem*);
    bool isZel(BattleItem*);
    bool isKarma(BattleItem*);
    bool isMultiObject(BattleItem*);
    void cacheCgg(std::string, cocos2d::CCMutableArray<cocos2d::CCString*>*);
    void cacheCgs(std::string, cocos2d::CCMutableArray<cocos2d::CCString*>*);
    void* getCacheCgg(std::string);
    void* getCacheCgs(std::string);
    void sendZombieItemDebugInfo();
    int getDispBattleCrystalCnt();
    int getDispScoreCrystalCnt();
    int getDispHeartCrystalCnt();
    int getDispZelCnt();
    bool getDispKarmaCnt();
    void multiTargetUnitCheck();
    bool multiIsBattleEffectOff();
    int multiGetMinDropItemDispPer();
    int getMaxMultiObjectDispCnt();
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    void* m_28;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
};
