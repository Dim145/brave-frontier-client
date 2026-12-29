#pragma once
// EdgeAnimeCgg: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class EdgeAnimeCggPart;
class EdgeAnimeCgg : public cocos2d::CCObject {
public:
    virtual std::string getFilePath() const; // 0x28
    virtual void setFilePath(std::string); // 0x30
    EdgeAnimeCgg();
    ~EdgeAnimeCgg();
    static EdgeAnimeCgg* cggWithFile(std::string);
    void read(std::string);
    void* cggWithArray(cocos2d::CCMutableArray<cocos2d::CCString*>*);
    void read(cocos2d::CCMutableArray<cocos2d::CCString*>*);
    void* getSprites(cocos2d::CCSpriteBatchNode*, int, float, float, bool, bool, float, float, int);
    void* getSprites(cocos2d::CCMutableArray<cocos2d::CCTexture2D*>*, int, float, float, bool, bool, float, float, int);
    void* getGroup(int);
    bool isBlend();
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    EdgeAnimeCggPart* m_28;
    bool m_30;
    char _p31[0x7];
    bool m_38;
    char _p39[0xf];
    void* m_48;
    bool m_50;
    char _p51[0x7];
    std::string m_58;
};
