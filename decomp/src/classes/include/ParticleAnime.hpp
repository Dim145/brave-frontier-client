#pragma once
// ParticleAnime: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class ParticleAnime : public cocos2d::CCParticleSystemQuad {
public:
    // overrides a cocos2d method (use its return type): virtual ? draw(); // 0x1f8
    ParticleAnime();
    ~ParticleAnime();
    static ParticleAnime* create(std::string);
    void process();
    bool getIsEnable();
    int getWaitFrame();
    void setWaitFrame(int);
    std::string getAnimeID();
    void setAnimeID(std::string);
    bool getIsStart();
    void setIsStart(bool);
    void setLayerID(int);
    void setPosition(float, float);
    float getAnimeX();
    float getAnimeY();
    float setZorder(int);
    void setPauseFlg(bool);
    bool getPauseFlg();
    void deleteAnime();
    // members
    int m_2f8;
    int m_2fc;
    std::string m_300;
    bool m_318;
    char _p319[0x7];
    void* m_320;
    void* m_328;
    void* m_330;
    int m_338;
    bool m_33c;
};
