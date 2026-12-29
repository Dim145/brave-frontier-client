#pragma once
// SaveUtils: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SaveUtils {
public:
    static void saveUserDefaults(std::string, std::string);
    static void* loadUserDefaults(std::string);
    static void saveKeyChain(char const*, std::string, std::string);
    static void* loadKeyChain(char const*);
    static void deleteKeyChain(std::string, char const*);
    static std::string getAccontNameFromKeyChain(char const*);
    static std::string getPasswordFromKeyChain(char const*);
    // members
    char _p0[0x8];
    void* m_8;
    void* m_10;
};
