#pragma once

#include <string>

#include "cocos2d.h"
#include "CCMutableArray.h"
#include "CCMutableDictionaryP2.h"

class TrophyGradeMst : public cocos2d::CCObject
{
public:
    TrophyGradeMst();
    virtual ~TrophyGradeMst();

    std::string getTrophyGradeID();
    void setTrophyGradeID(std::string trophyGradeID);
    std::string getTrophyID();
    void setTrophyID(std::string trophyID);
    int getGrade();
    void setGrade(int grade);
    int getClearCond();
    void setClearCond(int clearCond);

private:
    std::string m_trophyGradeID; // 0x18
    std::string m_trophyID;      // 0x30
    int m_grade;                 // 0x48
    int m_clearCond;             // 0x4c
};

// List indexed by the grade id (getTrophyGradeID).
class TrophyGradeMstList : public cocos2d::CCObject
{
public:
    static TrophyGradeMstList *shared();

    TrophyGradeMstList();
    virtual ~TrophyGradeMstList();

    void addObject(TrophyGradeMst *mst);
    void removeAllObjects();
    int getCount();
    cocos2d::CCMutableArray<TrophyGradeMst *> *getList();
    cocos2d::CCMutableArray<TrophyGradeMst *> *getList(std::string trophyID);
    TrophyGradeMst *getObject(std::string trophyGradeID);
    bool isAllZero(std::string trophyID);

private:
    cocos2d::CCMutableDictionary<std::string, TrophyGradeMst *> *m_dict; // 0x18
};
