#pragma once
// EdgeAnimeCgs: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class EdgeAnimeCgsFrame;
class EdgeAnimeCgs : public cocos2d::CCObject {
public:
    EdgeAnimeCgs();
    ~EdgeAnimeCgs();
    static EdgeAnimeCgs* cgsWithFile(std::string);
    void read(std::string);
    void* cgsWithArray(cocos2d::CCMutableArray<cocos2d::CCString*>*);
    void read(cocos2d::CCMutableArray<cocos2d::CCString*>*);
    int getFrameCount();
    EdgeAnimeCgsFrame* getCgsFrame(int);
    int getAfterMode();
    void setAfterMode(int);
    int getNextCgsID();
    void setNextCgsID(int);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    void* m_28;
    char _p30[0x8];
    void* m_38;
    int m_40;
    int m_44;
};
