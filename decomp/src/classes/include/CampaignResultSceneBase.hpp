#pragma once
// CampaignResultSceneBase: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <CampaignSceneBase.hpp>
class GameSprite;
class SpriteButton;
class StringLabel;
class StringLabelList;
class CampaignResultSceneBase : public CampaignSceneBase {
public:
    void* getRecStopButton();
    void setRecStopButton(SpriteButton*);
    CampaignResultSceneBase();
    ~CampaignResultSceneBase();
    void slideInLayer(int, float);
    void slideOutLayer(int);
    double slideOutTitleLayer();
    void setMoveSprite(GameSprite*, float, float, int);
    void setMoveLabel(StringLabelList*, float, float, int);
    bool checkActionSprite(std::string, std::string);
    bool checkActionLabel(std::string, std::string);
    void setMoveSpriteLeftIn(int, std::string, GameSprite*);
    void moveActionLeftIn(GameSprite*, float, float);
    void setMoveLabelLeftIn(int, std::string, std::string);
    float moveActionLeftIn(StringLabel*, float, float);
    long long setMoveNumLeftIn(int, std::string, int);
    void* setMoveNumLeftIn(int, std::string, int, cocos2d::CCPoint);
    float getCountAnimeValue(float);
    bool countUp();
    int getThetotalBonusDia();
    int getThetotalBonusZel();
    int getThetotalBonusKarma();
    void resultEndNextScene();
    // members
    int m_344;
    float m_348;
    char _p34c[0x4];
    float m_350;
    float m_354;
    bool m_358;
    char _p359[0x3];
    int m_35c;
};
