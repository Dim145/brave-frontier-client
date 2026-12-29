#pragma once
// UserUnitDictionaryList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitDictionary;
class UserUnitDictionaryList : public cocos2d::CCObject {
public:
    static UserUnitDictionaryList* shared();
    UserUnitDictionaryList();
    ~UserUnitDictionaryList();
    void addObject(UserUnitDictionary*);
    int existUnitID(std::string);
    void removeAllObjects();
    int getCount();
    int getCountElement(int);
    void* get();
    void* getObject(int);
    UserUnitDictionary* getObjectWithUnitID(std::string);
    bool isUnitImgType(std::string);
    void unitImgTypeSet(std::string, int);
    void unitImgTypeSave();
    void unitImgTypeLoad();
    void unitCacheClearOff();
    // members
    char _p15[0x3];
    void* m_18;
    bool m_20;
    bool m_21;
};
