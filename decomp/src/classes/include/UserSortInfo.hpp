#pragma once
// UserSortInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserSortInfo : public cocos2d::CCObject {
public:
    static UserSortInfo* shared();
    UserSortInfo();
    ~UserSortInfo();
    bool getSelectTab();
    void setSelectTab(bool);
    int getSelectState1();
    void setSelectState1(int);
    int getSelectState2();
    void setSelectState2(int);
    int getOrderFlg();
    void setOrderFlg(int);
    long long getBitElem(int);
    long long getBitRare(int);
    bool isFilterUse();
    void selectAllFilter(int);
    void setFilterState2(long long);
    void setFlgWithSceneID(int);
    void getFlgWithSceneID(int);
    void* getFilterState1();
    void setFilterState1(long long);
    long long getFilterState2();
    // members
    bool m_15;
    char _p16[0x2];
    int m_18;
    int m_1c;
    int m_20;
    char _p24[0x4];
    void* m_28;
    void* m_30;
};
