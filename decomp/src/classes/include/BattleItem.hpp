#pragma once
// BattleItem: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BattleParty;
class BattleUnit;
class BattleItem : public BattleObject {
public:
    virtual void stopAction(); // 0x228
    virtual void reStartAction(); // 0x230
    virtual float getSortY(); // 0x238
    virtual void setZorder(int); // 0x240
    virtual cocos2d::CCPoint getDestPoint() = 0; // 0x248
    virtual void update(); // 0x250
    virtual bool isMove() = 0; // 0x258
    virtual void initItem(int, cocos2d::CCRect) = 0; // 0x260
    virtual void initItemMove() = 0; // 0x268
    virtual void exitItemMove() = 0; // 0x270
    virtual cocos2d::CCSize getItemSize() = 0; // 0x278
    virtual cocos2d::CCPoint getItemPosition() = 0; // 0x280
    virtual void endInit(); // 0x288
    BattleItem();
    ~BattleItem();
    void init(int, cocos2d::CCRect);
    void* getDropAction(cocos2d::CCRect);
    void* getMoveAction(cocos2d::CCPoint);
    void exitMove();
    void* getFadeoutAction();
    long long createItemAnime(int, std::string, std::string, std::string, float);
    void initMove();
    bool isDisp();
    float getItemX();
    void setItemX(float);
    float getItemY();
    void setItemY(float);
    int getType();
    void setType(int);
    void* getTargetUnit();
    void setTargetUnit(BattleUnit*);
    void setItemValue(int);
    int getItemValue();
    void incItemValue(int);
    bool isMoveStart();
    void setTargetParty(BattleParty*);
    void setItemID(std::string);
    void* getBatchNode(std::string);
    void remove();
    bool isEnable();
    void setDisp(bool);
    void setCalcValue(int);
    int getCalcValue();
    int incCalcValue(int);
    // members
    bool m_15c;
    char _p15d[0x3];
    void* m_160;
    void* m_168;
    void* m_170;
    char _p178[0x8];
    void* m_180;
    SafeInt m_188;
    float m_194;
    float m_198;
    int m_19c;
    void* m_1a0;
    char _p1a8[0x4];
    bool m_1ac;
    bool m_1ad;
    char _p1ae[0x2];
    void* m_1b0;
    char _p1b8[0x20];
    int m_1d8;
    int m_1dc;
    SafeInt m_1e0;
    int m_1ec;
    bool m_1f0;
    char _p1f1[0x3];
    int m_1f4;
    double m_1f8;
    int m_200;
};
