#pragma once
// SummonerUnitUtils: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameSprite;
class SummonerImageMst;
class UnitStatusInfo;
class UserSummonerArmsInfo;
class UserUnitInfo;
class UserUnitInfoBase;
class SummonerUnitUtils {
public:
    static int getMaxSummonerUnitLevel();
    static int getMaxArmLevel();
    static int getMaxElementLevel();
    static int getElementLevel(int);
    static int getElementExp(int);
    static int getArmLevel();
    static int getArmExp();
    static void setLvIcon(GameScene*, std::string, std::string, int, int, float, float, float, float, int);
    static float getMaxUnitParameter(int, int);
    static float getSummonLimit(int, int, int);
    static int getMaxBBLevel(int, int);
    static int getMaxSBBLevel(int, int);
    static bool getExSkillFlg(int, int);
    static bool getUBBFlg(int, int);
    static int getFEFlg(int, int);
    static int getUnitLimitBaseHP(UserUnitInfoBase*);
    static int getUnitLimitAddHP(UserUnitInfoBase*);
    static int getUnitLimitExtHP(UserUnitInfoBase*);
    static int getUnitLimitTotalHP(UserUnitInfoBase*);
    static int getUnitLimitBaseAtk(UserUnitInfoBase*);
    static int getUnitLimitAddAtk(UserUnitInfoBase*);
    static int getUnitLimitExtAtk(UserUnitInfoBase*);
    static int getUnitLimitTotalAtk(UserUnitInfoBase*);
    static int getUnitLimitBaseDef(UserUnitInfoBase*);
    static int getUnitLimitAddDef(UserUnitInfoBase*);
    static int getUnitLimitExtDef(UserUnitInfoBase*);
    static int getUnitLimitTotalDef(UserUnitInfoBase*);
    static int getUnitLimitBaseHel(UserUnitInfoBase*);
    static int getUnitLimitAddHel(UserUnitInfoBase*);
    static int getUnitLimitExtHel(UserUnitInfoBase*);
    static int getUnitLimitTotalHel(UserUnitInfoBase*);
    static int getunitLimitIncBBGageValue(int, int);
    static void* getBbSkillInfo(UserSummonerArmsInfo*);
    static void* getBbSkillInfo(UserSummonerArmsInfo*, int, int);
    static void* getBbSkillInfo(UnitStatusInfo*);
    static void* getSbbSkillInfo(UserSummonerArmsInfo*);
    static void* getSbbSkillInfo(UserSummonerArmsInfo*, int, int);
    static void* getSbbSkillInfo(UnitStatusInfo*);
    static void* getUbbSkillInfo(UserSummonerArmsInfo*);
    static void* getUbbSkillInfo(UserSummonerArmsInfo*, int, int);
    static void* getUbbSkillInfo(UnitStatusInfo*);
    static int getBbLevel(std::string);
    static int getBbLevel(UserSummonerArmsInfo*);
    static int getBbLevel(UnitStatusInfo*);
    static int getSbbLevel(std::string);
    static int getSbbLevel(UserSummonerArmsInfo*);
    static int getSbbLevel(UnitStatusInfo*);
    static int getUbbLevel(std::string);
    static int getUbbLevel(UserSummonerArmsInfo*);
    static int getUbbLevel(UnitStatusInfo*);
    static int getMixZel(cocos2d::CCMutableArray<UserUnitInfo*>*);
    static int getMixArmExp(cocos2d::CCMutableArray<UserUnitInfo*>*);
    static int getMixSp(cocos2d::CCMutableArray<UserUnitInfo*>*);
    static int getRestSummonerUnitExp();
    static int getNeedSummonerUnitExp(int);
    static float getRestSummonerUnitExpPer();
    static int getRestArmExp(UserSummonerArmsInfo*);
    static int getRestArmExp(UserSummonerArmsInfo*, int, int);
    static int getNeedArmExp(UserSummonerArmsInfo*, int);
    static float getRestArmExpPer(UserSummonerArmsInfo*);
    static void getRestArmExpPer(UserSummonerArmsInfo*, int, int);
    static int getRestElementExp(int);
    static int getRestElementExp(int, int, int);
    static int getNeedElementExp(int, int);
    static float getRestElementExpPer(int, int, int);
    static std::string getEp3MstParam(std::string, std::string);
    static int getReinModeOnFixPtHalf(std::string);
    static void* getUnitTexture(SummonerImageMst*);
    static GameSprite* getUnitSprite(SummonerImageMst*);
    static GameSprite* getUnitTableTexture(std::string);
    static void* getUnitTableSprite(std::string);
    SummonerUnitUtils();
    ~SummonerUnitUtils();
    // members
    char _p0[0x8];
    void* m_8;
    void* m_10;
};
