#pragma once
// PartyEditScrlPage: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class PartyEditScrlPage : public ScrlObject {
public:
    virtual cocos2d::CCRect getObjRect(); // 0x228
    virtual void updatePosition(float, float); // 0x230
    virtual void addObject(int, float, float); // 0x240
    PartyEditScrlPage();
    ~PartyEditScrlPage();
    void setClip();
    void setDeckNum(int);
    int getDeckNum();
    void setLayerID(int);
    int getLayerID();
    void setSkillLayer(int);
    int getSkillLayer();
    // members
    int m_1a0;
    char _p1a4[0xc];
    int m_1b0;
    int m_1b4;
};
