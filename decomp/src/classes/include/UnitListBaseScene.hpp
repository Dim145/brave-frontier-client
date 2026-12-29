#pragma once
// UnitListBaseScene: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserUnitInfo;
class UnitListBaseScene : public GameScene {
public:
    struct UnitSpriteBuffer { cocos2d::CCNode* a; cocos2d::CCNode* b; cocos2d::CCNode* c; };
    virtual void onSceneVisible() = 0; // 0x230
    virtual void onSceneInvisible(); // 0x248
    virtual void updateEvent(); // 0x3a8
    virtual void updateUnitVisible(int, bool); // 0x3f0
    virtual void sortUnitList(); // 0x3f8
    virtual void setUnitList(int, int) = 0; // 0x400
    virtual bool isAddSummonerToUnitList(); // 0x408
    UnitListBaseScene(char const*);
    ~UnitListBaseScene();
    void onSceneVisible(int);
    void onSceneVisibleResetUnit(int);
    void removeExSkillGive(int);
    void onSceneVisibleResetParam(int, int, int, int);
    void onSceneVisibleResetParam(int, int, int, int, int);
    void setPageNumMax();
    void setLineNum(int);
    void setScrlH();
    void setPageChangeButton(int, int, int);
    void setupScrollBar(int, int);
    void setupCountBadge(int, int);
    void setFilterBtn(int, int);
    void setPageNumInfo(int, bool);
    void onSceneVisibleResetScroll(int);
    void onSceneVisibleLoadUnit(int);
    void onSceneVisibleEnd();
    void changeSortLabel();
    void updateEvent(int);
    int getDispUnitCount();
    void updateUnitVisible(int);
    int getUnitDumpIndex(int);
    bool getUnitVisibleFlg(int, int, int);
    bool getUnitVisibleFlg(int, int);
    bool isTouchCheckPageChange(cocos2d::CCTouch*, int);
    void changePageDirect(int);
    void changePage(int);
    int isTouchUnitThumbnail(cocos2d::CCTouch*, int);
    void setupRemoveFilterButton(int, int, int);
    void setupMask(int, std::string, float, float);
    void setupMask(int, std::string, float, float, bool);
    void createExSkillGive(int, UserUnitInfo*, int);
    void removeExSkillGive(int, UserUnitInfo*);
    void removeExSkillGive(int, std::string);
    void removeAllExSkillGive(int);
    void setupNewIcon(UserUnitInfo*, int, std::string, float, float, float, float);
    void setupUnitThumbnail(UserUnitInfo*, std::string, int, int, float, float, UnitListBaseScene::UnitSpriteBuffer*);
    void setupUnitThumbnail(UserUnitInfo*, std::string, int, int, float, float, int, UnitListBaseScene::UnitSpriteBuffer*);
    void setUnitMaskVisible(std::string, bool);
    void pushSortScene(int, int, int);
    void pushRemoveFilter(GameScene*, int);
    void setLineNum();
    void clearVisibleUIList();
    // members
    int m_338;
    int m_33c;
    int m_340;
    int m_344;
    bool m_348;
    char _p349[0x7];
    void* m_350;
    cocos2d::CCMutableArray<UserUnitInfo*>* m_358;
    std::vector<std::string> m_360;
    std::vector<UnitSpriteBuffer> m_378;
    int m_390;
    bool m_394;
    char _p395[0x3];
    int m_398;
    int m_39c;
    bool m_3a0;
    char _p3a1[0x3];
    int m_3a4;
    int m_3a8;
    int m_3ac;
    int m_3b0;
    int m_3b4;
    bool m_3b8;
    char _p3b9[0x3];
    int m_3bc;
    int m_3c0;
    bool m_3c4;
    bool m_3c5;
    bool m_3c6;
    int m_3c8;
    char _p3cc[0x4];
    std::vector<std::string> m_3d0;
};
