#pragma once
// TextManager: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class TextManager : public cocos2d::CCObject {
public:
    static TextManager* shared();
    ~TextManager();
    std::string const& getText(std::string const&);
    TextManager();
    void loadCsvList();
    std::string const& getText(char const*);
    void reload();
    void loadCsv(cocos2d::CCMutableArray<cocos2d::CCString*>*);
    std::string getFileName();
    void loadCsvList(std::string);
    void* getMstText(std::string const&, std::string const&);
    // members
    bool m_15;
    char _p16[0x2];
    void* m_18;
};
