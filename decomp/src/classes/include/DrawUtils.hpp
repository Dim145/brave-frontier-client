#pragma once
// DrawUtils: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class StringLabelList;
class GameSprite;
class GameScene;
class LayoutCache;
class DrawUtils {
public:
    static GameSprite* setImage(std::string, int, bool, bool, int, int, int);
    static void setImageRect(std::string, int, bool, bool, int, int, int, cocos2d::CCRect);
    static void setImageLayout(LayoutCache*, std::string, int, bool);
    static void* setImageLayout(LayoutCache*, std::string, int, bool, bool);
    static void* setImageLayout(LayoutCache*, std::string, int, bool, bool, int, int);
    static void* setImageLayout(LayoutCache*, std::string, int, bool, bool, int, int, bool);
    static void* setImageNode(cocos2d::CCSpriteBatchNode*, bool, int, int);
    static void* setImageNodeLayout(LayoutCache*, cocos2d::CCSpriteBatchNode*, int, int);
    static void* setImageNodeLayout(LayoutCache*, cocos2d::CCSpriteBatchNode*, int, int, bool);
    static void* setImageNodeRect(cocos2d::CCSpriteBatchNode*, cocos2d::CCRect, int, int);
    static void setImageNodeRect(cocos2d::CCSpriteBatchNode*, cocos2d::CCRect, int, int, int, int);
    static void setLabel(int, std::string, int, int, int, int, int, int);
    static StringLabelList* setLabel(int, std::string, int, int, int, int, int, bool, cocos2d::_ccColor3B, int, int, bool);
    static void setLabelLayout(LayoutCache*, int, std::string, int, bool, int, int);
    static void* setLabelLayout(LayoutCache*, int, std::string, int, bool, int, int, cocos2d::_ccColor3B);
    static void* setLabelLayout(LayoutCache*, int, std::string, int, bool, int, int, cocos2d::_ccColor3B, int);
    static void* setRect(int, int, int, int, int, cocos2d::_ccColor3B, int, int);
    static void setLineLayout(LayoutCache*, int, int, int);
    static void setLineLayout(LayoutCache*, int, int, int, cocos2d::_ccColor3B);
    static void setYen(int, std::string, bool, int, int, bool, int);
    static void setProgressBar(int, std::string, cocos2d::CCRect, cocos2d::CCRect, bool, int, int, int, int, int);
    static void setProgressBarRect(int, int, int, int, int, int, cocos2d::_ccColor3B, cocos2d::_ccColor3B);
    static void* getMoveAction(cocos2d::CCPoint, float);
    static void* btnSet(int, int, int, std::string, int);
    static void* btnSet(int, int, int, std::string, std::string, int);
    static void windowFrameSet(int, int, int, int, int);
    static void windowFrameSetCache(GameScene*, int, int, int, int, int, std::string);
    static void windowFrameSetCacheDrawOff(GameScene*, std::string, bool);
    // members
    char _p0[0x10];
    void* m_10;
};
