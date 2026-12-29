#pragma once
// BattleTreasure: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BattleObject.hpp>
class BattleTreasureItem;
class BattleMimicInfo;
class EdgeAnime;
class MissionTreasureBoxDropInfo;
class SuperAnimEx;
class BattleTreasure : public BattleObject {
public:
    virtual void stopAction(); // 0x228
    virtual void reStartAction(); // 0x230
    virtual float getSortY(); // 0x238
    virtual void setZorder(int); // 0x240
    BattleTreasure();
    ~BattleTreasure();
    bool init();
    void create(std::string);
    void create(MissionTreasureBoxDropInfo*);
    void restartMission(float, float, MissionTreasureBoxDropInfo*, int);
    long long createTreasureAnime();
    bool isDrop();
    void dropTreasureBox(float, float);
    void setMimicInfo(BattleMimicInfo*);
    BattleMimicInfo* getMimicInfo();
    void openTreasureBox();
    void dropTreasureItem();
    void eraseTreasureBox();
    void actionEraseTreasureBox();
    bool isEraseTreasureBox();
    cocos2d::CCObject* drawingItem();
    cocos2d::CCRect getDropRect();
    void setTouchAnime();
    void setTouchAnimeVisible(bool);
    bool isDropTreasureItem();
    bool isOpenTreasureBox();
    cocos2d::CCRect getTouchRect();
    float getDropPer();
    void setDropPer(float);
    EdgeAnime* getTreasureAnime();
    std::string getStrParm();
    float getTreasureX();
    float getTreasureY();
    int getMaxZel();
    int getMaxKarma();
    void judgeDrop();
    void setDropFlg(bool);
    void setItemJudgeParam(float);
    float getItemJudgeParam();
    int getGroupOrder();
    // members
    float m_15c;
    cocos2d::CCMutableArray<BattleTreasureItem*>* m_160;
    EdgeAnime* m_168;
    EdgeAnime* m_170;
    bool m_178;
    bool m_179;
    char _p17a[0x6];
    BattleMimicInfo* m_180;
    std::string m_188;
    SuperAnimEx* m_1a0;
    bool m_1a8;
    char _p1a9[0x3];
    float m_1ac;
    int m_1b0;
};
