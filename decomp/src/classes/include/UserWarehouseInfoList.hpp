#pragma once
// UserWarehouseInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserWarehouseInfo;
class UserWarehouseInfoList : public cocos2d::CCObject {
public:
    static UserWarehouseInfoList* shared();
    UserWarehouseInfoList();
    ~UserWarehouseInfoList();
    void addObject(UserWarehouseInfo*);
    void insertObject(UserWarehouseInfo*, int);
    void removeAllObjects();
    void removeObject(UserWarehouseInfo*);
    void removeObjectWithItemIndex(int);
    int getCount();
    int getActiveCount();
    int getPossessionCount(std::string);
    int getSphereCount();
    int getSphereEqpCount();
    int getSphereEqpCount(std::string);
    int getSphereFavoCount(std::string);
    int getBonusItemCount(bool);
    int exist(std::string);
    void setFavorite();
    std::string getAllKeys();
    UserWarehouseInfo* getObject(int);
    UserWarehouseInfo* getObjectAtItemIndex(int);
    cocos2d::CCMutableArray<UserWarehouseInfo*>* get();
    void* getSphereList();
    void refresh();
    // members
    char _p15[0x3];
    void* m_18;
};
