#pragma once
// PvpFixedSettingMstList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class PvpFixedSettingMst;
class PvpFixedSettingMstList : public cocos2d::CCObject {
public:
    static PvpFixedSettingMstList* shared();
    ~PvpFixedSettingMstList();
    PvpFixedSettingMstList();
    void* getList() const;
    PvpFixedSettingMst* getObject(std::string) const;
    void addObject(PvpFixedSettingMst*);
    void removeAllObjects();
    int getCount() const;
    // members
    char _p15[0x3];
    void* m_18;
};
