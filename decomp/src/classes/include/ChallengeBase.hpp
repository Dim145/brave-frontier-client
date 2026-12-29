#pragma once
// ChallengeBase: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <GameScene.hpp>
class SpriteButton;
class LayoutCache;
class MissionMst;
class DungeonMst;
class ChallengeBase : public GameScene {
public:
    ChallengeBase(char const*);
    void backImg();
    void footerMask();
    void dummySubHeaderLob();
    void dummySubHeaderTop();
    MissionMst* getMisMst();
    void windowFrameSet1();
    void windowFrameSet2();
    void windowBar(int, int, int, int, int);
    SpriteButton* btnSet1(std::string, std::string, std::string, int);
    SpriteButton* btnSet2(std::string, std::string, std::string, int);
    void naviTextN(std::string, int);
    void* imgSet(std::string, std::string, int, bool, bool, int, int, bool);
    void labelSet(std::string, int, std::string, int, bool);
    void naviTextM(std::string, int);
    void* imgSet(std::string, std::string, int, bool);
    void* imgSet(std::string, std::string, int, bool, bool);
    void* imgSet(std::string, std::string, int, bool, bool, int, int);
    void imgSetList(LayoutCache*, std::string, int, bool, int);
    void imgSetList(LayoutCache*, std::string, int, bool, int, bool);
    void* nodeImgSet(LayoutCache*, cocos2d::CCSpriteBatchNode*, int);
    void* nodeImgSet(LayoutCache*, cocos2d::CCSpriteBatchNode*, int, bool);
    void rectSet(std::string, int);
    void lineSet(std::string, int);
    void lineSet(LayoutCache*, int, int);
    void* labelSet(LayoutCache*, int, std::string, int, bool, int);
    long long maxPoint(MissionMst*);
    void maxPointUpData(long long);
    void* getFroMst();
    DungeonMst* getDunMst();
    int getAreaType();
    void* getRein();
    void* getUnitMst(int);
    int getUnitRare(int);
    int getUnitElement(int);
    int getUnitSex(int);
    int getUnitTribe(int);
    bool dummySet();
    bool dummyRanking();
    void dummyCreateMvpMst(int, std::string, std::string, std::string);
    void dummyCreateRanking(int, int, std::string, std::string, std::string, std::string, int, long long, int, int);
    void dummyCreateReward(std::string, int, int, int, std::string, int, std::string);
    void dummyCreateResRewPt(int, int, std::string, int, std::string);
    void dummyCreateResRewPg(int, int, std::string, int, std::string);
    void dummyCreateItem(std::string, std::string, std::string, std::string);
    // members
    void* m_338;
    char _p340[0x4];
    int m_344;
    int m_348;
    int m_34c;
    int m_350;
    int m_354;
    int m_358;
    int m_35c;
    int m_360;
    int m_364;
    int m_368;
};
