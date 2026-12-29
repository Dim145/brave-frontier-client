#pragma once
// UserEquipItemInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class StringLabel;
class UserEquipItemInfo : public cocos2d::CCObject {
public:
    UserEquipItemInfo();
    void setItemNum(int);
    ~UserEquipItemInfo();
    static int getInstanceID();
    std::string getItemID();
    void setItemID(std::string);
    int getDispOrder();
    void setDispOrder(int);
    int getItemNum();
    int decode(int);
    int encode(int);
    void incItemNum(int);
    void decItemNum(int);
    void useItem();
    void* getItemNumLabel();
    void setItemNumLabel(StringLabel*);
    int getItemNumOrig();
    void setItemNumOrig(int);
    int getUseNum();
    int getItemNumIgnoreItemRefresh();
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    std::string m_20;
    int m_38;
    SafeInt m_3c;
    SafeInt m_48;
    char _p54[0x4];
    void* m_58;
    SafeInt m_60;
};
