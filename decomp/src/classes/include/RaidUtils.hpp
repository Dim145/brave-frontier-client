#pragma once
// RaidUtils: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class RaidBossMst;
class GameScene;
class LayoutControl;
class RaidMissionMst;
class RaidMissionUesrInfo;
class RaidUserBagInfo;
class RecipeMaterial;
class RecipeMst;
class StringLabelList;
class RaidUtils {
public:
    static bool isMixPossible(RecipeMst*);
    static bool isMixElemEnough(RecipeMaterial*);
    static int getBagItemNum(std::string);
    static void incBagItem(std::string, int);
    static void decBagItem(RaidUserBagInfo*, int);
    static void decBagItem(std::string, int);
    static int getCreateFrameID(std::string);
    static void createItemMixConnectList(std::string, std::string, std::string);
    static void userInfoDraw(GameScene*, int, int, int);
    static void userInfoDrawIndex(GameScene*, RaidMissionUesrInfo*, int, int, int, int);
    static void userInfoIconAnim(GameScene*);
    static void questTimeSet(GameScene*, int, int, int, int);
    static void questTimeCount(GameScene*, int);
    static void checkUnitHP();
    static void windowFrameSet4(int, int, int, int, int);
    static void drawInfo(GameScene*, int, int, int, int, RaidMissionMst*, int, bool, bool);
    static void drawMisCondClear(GameScene*, RaidMissionMst*, int, cocos2d::CCMutableDictionary<std::string, LayoutControl*>*, StringLabelList*, int, int, int);
    static void* getMisCondClearList();
    static void setBossClearString(std::string, int, std::string&, std::string&, int);
    static void setEnemyClearString(int, int, std::string&, std::string&, int);
    static void setItemClearString(int, int, std::string&, std::string&, int);
    static bool resErrWindowTiming();
    static void initRaidBattle();
    static RaidBossMst* getRaidBossMst(std::string);
    static void* setDrawBalloon(int, cocos2d::CCPoint, cocos2d::CCPoint, int, float, bool, bool);
    static void* getBalloonAction(float);
    static void* setDrawStamp(std::string, int, cocos2d::CCPoint, cocos2d::CCPoint, int, float, bool);
    static bool roomInfoUpDate();
    static std::string getPartyUnitIDList();
    static bool raidEqpItemFull();
    RaidUtils();
    ~RaidUtils();
    static std::vector<int> getVectorOfAllowedElementsByMissionID(std::string);
    static int isCurrentMissionElementRestricted();
    // members
    char _p0[0x8];
    void* m_8;
    void* m_10;
};
