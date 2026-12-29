#pragma once
// BuffDescList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BuffDescList : public cocos2d::CCObject {
public:
    static BuffDescList* shared();
    BuffDescList();
    ~BuffDescList();
    std::string getDesc(int);
    std::string getShortDesc(int);
    void loadCsvList();
    std::string getDescSg(int);
    std::string getShortDescSg(int);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    char _p28[0x8];
    void* m_30;
    void* m_38;
    char _p40[0x8];
    bool m_48;
    char _p49[0x7];
    void* m_50;
    void* m_58;
    char _p60[0x8];
    void* m_68;
    void* m_70;
};
