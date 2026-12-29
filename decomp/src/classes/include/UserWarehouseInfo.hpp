#pragma once
// UserWarehouseInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserWarehouseInfo : public cocos2d::CCObject {
public:
    UserWarehouseInfo();
    ~UserWarehouseInfo();
    static int getInstanceID();
    int getItemIndex();
    void setItemIndex(int);
    std::string getItemID();
    void setItemID(std::string);
    int getItemNum();
    void setItemNum(int);
    void decItemNum(int);
    void incItemNum(int);
    void setNewFlg(int);
    int getNewFlg();
    void setFavoFlg(int);
    int getFavoFlg();
    void setEvoCount(int);
    int getEvoCount();
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    std::string m_20;
    SafeInt m_38;
    int m_44;
    int m_48;
    int m_4c;
};
