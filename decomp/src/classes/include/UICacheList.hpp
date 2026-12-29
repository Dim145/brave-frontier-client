#pragma once
// UICacheList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BitmapLabel;
class BitmapLabelEx;
class EdgeAnime;
class GameSprite;
class ParticleAnime;
class ProgressBar;
class SpriteButton;
class StringLabel;
class StringLabelList;
class SuperAnimEx;
class SystemWindow;
class TouchObject;
class UICache;
class UICacheList : public cocos2d::CCObject {
public:
    static void* shared();
    UICacheList();
    ~UICacheList();
    void removeObject(UICache*);
    void removeAllObjects();
    int getCount();
    bool exist(std::string);
    void remove(std::string);
    void removeSprite(std::string, std::string);
    void* getCache(std::string);
    void setSprite(std::string, std::string, GameSprite*);
    void setSpriteButton(std::string, std::string, SpriteButton*);
    void setStringLabel(std::string, std::string, StringLabel*);
    void setBitmapLabel(std::string, std::string, BitmapLabel*);
    void setStringLabelList(std::string, std::string, StringLabelList*);
    void removeStringLabelList(std::string, std::string);
    void setString(std::string, std::string, std::string);
    void* getSprite(std::string, std::string);
    void* getSpriteCache(std::string, std::string);
    void* getSpriteButton(std::string, std::string);
    void* getStringLabel(std::string, std::string);
    void* getBitmapLabel(std::string, std::string);
    StringLabelList* getStringLabelList(std::string, std::string);
    std::string getString(std::string, std::string);
    void setIsVisible(std::string, bool);
    std::string getPosition(std::string);
    void setPosition(std::string, cocos2d::CCPoint);
    void getIntValue(std::string);
    void setIntValue(std::string, int);
    void setSystemWindow(std::string, std::string, SystemWindow*);
    void* getSystemWindow(std::string, std::string);
    void* getAnime(std::string, std::string);
    void setAnime(std::string, std::string, EdgeAnime*);
    void* getSwfAnime(std::string, std::string);
    void setSwfAnime(std::string, std::string, SuperAnimEx*);
    void* getParticleAnime(std::string, std::string);
    void setParticleAnime(std::string, std::string, ParticleAnime*);
    void* getProgressBar(std::string, std::string);
    void setProgressBar(std::string, std::string, ProgressBar*);
    void setBitmapLabelEx(std::string, std::string, BitmapLabelEx*);
    void* getBitmapLabelEx(std::string, std::string);
    void setBatchNode(std::string, std::string, cocos2d::CCSpriteBatchNode*);
    void* getBatchNode(std::string, std::string);
    void setTouchObject(std::string, std::string, TouchObject*);
    void* getTouchObject(std::string, std::string);
    void delCacheKey(std::string);
    // members
    char _p15[0x3];
    void* m_18;
};
