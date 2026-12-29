#pragma once
// GuardianAICastedToAIMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class AIMst;
class GuardianAICastedToAIMstList : public cocos2d::CCObject {
public:
    static GuardianAICastedToAIMstList* shared();
    void removeAllObjects();
    void addObject(AIMst*);
    GuardianAICastedToAIMstList();
    ~GuardianAICastedToAIMstList();
    void* getCount();
    void* getObject(int);
    void* getObject(std::string, int);
    cocos2d::CCMutableArray<AIMst*>* getObjectList(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
