#pragma once
// AutobattleSettingsLabelsScrlObject: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AutoBattleOrderStruct;
class LayoutCacheList;
class AutobattleSettingsLabelsScrlObject : public ScrlObject {
public:
    virtual void setVisible(bool); // 0xc8
    virtual cocos2d::CCRect getObjRect(); // 0x228
    virtual void updatePosition(float, float); // 0x230
    virtual void addObject(int, float, float); // 0x240
    void setLayerId(int);
    void updateTexts();
    AutobattleSettingsLabelsScrlObject(AutoBattleOrderStruct*, LayoutCacheList*);
    ~AutobattleSettingsLabelsScrlObject();
    int getLayerId();
    // members
    void* m_1a0;
    void* m_1a8;
    void* m_1b0;
    void* m_1b8;
    void* m_1c0;
    void* m_1c8;
    void* m_1d0;
    void* m_1d8;
    int m_1e0;
};
