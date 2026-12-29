#pragma once
// SoundPlayer: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class SoundPlayer : public cocos2d::CCObject {
public:
    virtual ~SoundPlayer();
    static SoundPlayer* shared();
    SoundPlayer();
    bool _isS2();
    void preloadSe();
    void getEngine();
    void playBgm(std::string);
    void playBgm(std::string const&, bool);
    std::string getBgmPath();
    int playSe(std::string);
    int playSe(std::string, bool);
    void getSeVolume();
    void unloadEffectLRU();
    void playLocalBgm(std::string);
    void playLocalBgm(std::string const&, bool);
    int playLocalSe(std::string);
    int playLocalSe(std::string, bool);
    void setBgmVolume(float);
    void setSeVolume(float);
    float getBgmVolume();
    void stopBgm();
    void startBgm();
    float stopSe();
    void stopSe(unsigned int);
    void stopAll();
    bool isPlayBgm();
    void preloadEffect(std::string);
    void preloadLocalSe();
    void unloadAllEffects();
    // members
    char _p15[0x3];
    std::string m_18;
    void* m_30;
    void* m_38;
    void* m_40;
    int m_48;
};
