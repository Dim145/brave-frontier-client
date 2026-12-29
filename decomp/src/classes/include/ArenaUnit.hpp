#pragma once
// ArenaUnit: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BattleActionStatus.hpp>
class BattleUnit;
class BitmapLabelEx;
class EdgeAnime;
class GameScene;
class GameSprite;
class NpcUnitParse;
class ProgressBar;
class StringLabelList;
class SuperAnimEx;
class ArenaUnit {
public:
    virtual ~ArenaUnit();
    virtual GameSprite* getSkillLabelSprite() const; // 0x10
    virtual void setSkillLabelSprite(GameSprite*); // 0x18
    virtual GameSprite* getExtraSkillLabelSprite() const; // 0x20
    virtual int setExtraSkillLabelSprite(GameSprite*); // 0x28
    virtual GameSprite* getUltimateSkillLabelSprite() const; // 0x30
    virtual void setUltimateSkillLabelSprite(GameSprite*); // 0x38
    virtual ProgressBar* getUltimateSkillGage() const; // 0x40
    virtual void setUltimateSkillGage(ProgressBar*); // 0x48
    virtual void* getUltimateSkillBgAnime() const; // 0x50
    virtual void setUltimateSkillBgAnime(EdgeAnime*); // 0x58
    virtual void* getUltimateSkillBarAnime() const; // 0x60
    virtual void setUltimateSkillBarAnime(EdgeAnime*); // 0x68
    virtual void* getOverDriveBgAnime() const; // 0x70
    virtual void setOverDriveBgAnime(EdgeAnime*); // 0x78
    ArenaUnit();
    void updateHp(BattleUnit*);
    void updateHp(BattleUnit*, bool);
    void setBgRedVisible(bool);
    void updateSkillGage(BattleUnit*);
    void updateSkillGage(BattleUnit*, bool);
    void multiMbbSkillGageDraw();
    void updateUnitStatus(BattleUnit*);
    void decSkillGageEffect(BattleUnit*);
    void setHpGage(GameScene*, cocos2d::CCSpriteBatchNode*, float, float, float, float);
    void setHpGage(GameScene*, cocos2d::CCSpriteBatchNode*, float, float, float, float, bool);
    void setHpGage(ProgressBar*);
    void setHpGageYellow(ProgressBar*);
    void setHpGageRed(ProgressBar*);
    void setSkillGage(GameScene*, cocos2d::CCSpriteBatchNode*, float, float, float, float, bool);
    void setSkillGage(ProgressBar*);
    void setExtraSkillGage(ProgressBar*);
    void setCurseSkillGage(GameSprite*);
    void multiSetHpGageOthers(GameScene*, cocos2d::CCSpriteBatchNode*, float, float, float, float, bool);
    void multiSetSkillGageOthers(GameScene*, cocos2d::CCSpriteBatchNode*, float, float, float, float, bool);
    ProgressBar* getHpGage();
    ProgressBar* getHpGageYellow();
    ProgressBar* getHpGageRed();
    void setHpLabel(BitmapLabelEx*);
    BitmapLabelEx* getHpLabel();
    ProgressBar* getSkillGage();
    void* getExtraSkillGage();
    void setHpCharLabel(GameSprite*, int);
    void* getHpCharLabel();
    void* offSkillLight();
    void setThum(GameSprite*);
    GameSprite* getThum();
    void setThumFlash(GameSprite*);
    void* getThumFlash();
    void setDownMask(GameSprite*);
    void* getDownMask();
    void setDownSprite(GameSprite*);
    void* getDownSprite();
    void dead(BattleUnit*);
    void vibeThum();
    void setSkillAura(BattleUnit*);
    void* getSkillAura();
    void setCurseIcon(GameSprite*);
    GameSprite* getCurseIcon();
    void setParalysisAnime(SuperAnimEx*);
    void* getParalysisAnime();
    void setCurseIconVisible(bool);
    void setDoomIcon(GameSprite*);
    void* getDoomIcon();
    void setDoomIconVisible(bool);
    void updateStateEffect(BattleUnit*);
    void refreshSkillGageVisible(BattleUnit*, bool);
    void skillBarAnimeVisible(bool);
    void updateFeBonusEffect(BattleUnit*);
    void copyNpcParams(BattleUnit*, NpcUnitParse*, bool, bool);
    void setSkillBgAnime(EdgeAnime*);
    void* getSkillBgAnime();
    void setExtraSkillBgAnime(EdgeAnime*);
    void* getExtraSkillBgAnime();
    void setSkillBarAnime(EdgeAnime*);
    void* getSkillBarAnime();
    void setExtraSkillBarAnime(EdgeAnime*);
    void* getExtraSkillBarAnime();
    void setSkillGageBase(GameSprite*);
    GameSprite* getSkillGageBase();
    void setBgRed(GameSprite*);
    GameSprite* getBgRed();
    void setSummonNotImage(GameSprite*);
    GameSprite* getSummonNotImage();
    void setSummonLimitLabel(StringLabelList*);
    StringLabelList* getSummonLimitLabel();
    void setArenaElementIcon(GameSprite*);
    void* getArenaElementIcon();
    void setFeBonusAnim(GameSprite*);
    void* getFeBonusAnim();
    void deadInfoDel(BattleUnit*);
    void setSkillUIVisible(bool);
    void setImminentDoomLabel(StringLabelList*);
    void* getImminentDoomLabel();
    void setHpGaugeShield(GameScene*, cocos2d::CCSpriteBatchNode*, float, float, float, float, bool);
    ProgressBar* getHpGaugeShield();
    void setHpGaugeScreen(GameScene*, cocos2d::CCSpriteBatchNode*, float, float, float, float, bool);
    ProgressBar* getHpGaugeScreen();
    void setArenaGlowElementIcon(SuperAnimEx*);
    void* getArenaGlowElementIcon();
    void setGlowElemIconVisible(bool);
    void setAmnesiaIcon(GameSprite*);
    void* getAmnesiaIcon();
    void setAmnesiaIconVisible(bool);
    void setMartyrIcon(GameSprite*);
    void* getMartyrIcon();
    void setMartyrIconVisible(bool);
    void setEnnuiIcon(GameSprite*);
    void* getEnnuiIcon();
    void setEnnuiIconVisible(bool);
    void updateStateEffect_SG(BattleUnit*);
    // members
    char _pad0[0xec];
    char _pf4[0x4];
    GameSprite* m_f8;
    void* m_100;
    void* m_108;
    void* m_110;
    int m_118;
    char _p11c[0x4];
    GameSprite* m_120;
    void* m_128;
    void* m_130;
    void* m_138;
    StringLabelList* m_140;
    float m_148;
    char _p14c[0x4];
    void* m_150;
    void* m_158;
    void* m_160;
    ProgressBar* m_168;
    EdgeAnime* m_170;
    EdgeAnime* m_178;
    EdgeAnime* m_180;
    void* m_188;
    void* m_190;
    void* m_198;
};
