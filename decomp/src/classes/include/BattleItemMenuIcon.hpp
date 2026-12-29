#pragma once
// BattleItemMenuIcon: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <ScrlObject.hpp>
class GameLayer;
class GameSprite;
class StringLabelList;
class BattleItemMenuIcon : public ScrlObject {
public:
    virtual cocos2d::CCRect getObjRect(); // 0x228
    virtual void updatePosition(float, float); // 0x230
    virtual void addObject(int, float, float); // 0x240
    BattleItemMenuIcon();
    ~BattleItemMenuIcon();
    void updateItemNum();
    void setItemID(std::string);
    std::string getItemID();
    void setItemNum(int);
    void incItemNum(int);
    void changeLayer(int);
    void setThumZorder(int);
    GameLayer* setNameZorder(int);
    void setStandSprite(GameSprite*);
    void setThumMaskVisible(bool);
    void setDispOrder(int);
    int getDispOrder();
    void setMultiFieldUseStr(std::string);
    void setMultiFieldUseVisible(bool);
    void setLabelOffset(float);
    // members
    GameSprite* m_1a0;
    char _p1a8[0x10];
    void* m_1b8;
    GameSprite* m_1c0;
    std::string m_1c8;
    int m_1e0;
    int m_1e4;
    int m_1e8;
    char _p1ec[0x4];
    StringLabelList* m_1f0;
    GameSprite* m_1f8;
    void* m_200;
    int m_208;
    char _p20c[0x4];
    std::string m_210;
    void* m_228;
    float m_230;
};
