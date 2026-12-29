#pragma once
// SoundRequestList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SoundRequest;
class SoundRequestList : public cocos2d::CCObject {
public:
    static SoundRequestList* shared();
    SoundRequestList();
    ~SoundRequestList();
    void addObject(SoundRequest*);
    void removeAllObjects();
    void* getCount();
    void* getObject(int);
    void playResourceBgm(std::string);
    void playResourceBgm(std::string, int);
    void playSound(std::string, int, int, int, bool);
    void playLocalBgm(std::string);
    void playLocalBgm(std::string, int);
    void playResourceSe(std::string);
    void playResourceSe(std::string, int, bool);
    void playResourceSe(std::string, int);
    void playLocalSe(std::string);
    void playLocalSe(std::string, int);
    void playLocalSe(std::string, int, bool);
    void process();
    void pause();
    void resume();
    // members
    char _p15[0x3];
    void* m_18;
    bool m_20;
};
