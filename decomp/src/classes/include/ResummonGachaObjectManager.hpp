#pragma once
// ResummonGachaObjectManager: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameScene;
class ResummonGachaObject;
class ResummonGachaObjectManager : public cocos2d::CCObject {
public:
    static ResummonGachaObjectManager* shared();
    ResummonGachaObjectManager();
    ~ResummonGachaObjectManager();
    void initialise(int, int, int, GameScene*);
    int getObjectRowCount();
    int getObjectRowHeight();
    cocos2d::CCMutableArray<cocos2d::CCString*>* getGachaUnitsList();
    cocos2d::CCMutableArray<cocos2d::CCString*>* getGachaEffectsList();
    void setMainTag(int);
    int getObjectCount();
    ResummonGachaObject* getObjectByIndex(int);
    void toggleObject(int);
    void clearCountBadge();
    void shrinkToggledObjAnim();
    bool isShrinkComplete();
    int getToggledCount();
    bool isObjectToggled(int);
    int getUserUnitIdByTag(int);
    ResummonGachaObject* getToggledObjectByIdx(int);
    void setResummonState(int);
    int getResummonState();
    void setLastResummonGachaId(std::string);
    std::string getLastResummonGachaId();
    void reset();
    void resetToggledObjects();
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    void* m_28;
    void* m_30;
    void* m_38;
    int m_40;
    int m_44;
    bool m_48;
    char _p49[0xf];
    void* m_58;
};
