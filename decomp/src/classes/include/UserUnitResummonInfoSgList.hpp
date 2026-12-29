#pragma once
// UserUnitResummonInfoSgList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitResummonInfoSg;
class UserUnitResummonInfoSgList : public cocos2d::CCObject {
public:
    static UserUnitResummonInfoSgList* shared();
    UserUnitResummonInfoSgList();
    ~UserUnitResummonInfoSgList();
    void addObject(UserUnitResummonInfoSg*);
    void removeAllObject();
    int getCount();
    UserUnitResummonInfoSg* getObject(int);
    // members
    char _p15[0x3];
    void* m_18;
};
