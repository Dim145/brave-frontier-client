#pragma once
// GraphicUtils: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameSprite;
class StringLabelList;
class UICacheList;
class GraphicUtils : public cocos2d::CCObject {
public:
    GraphicUtils();
    ~GraphicUtils();
    static GameSprite* fillRect(int, float, float, float, float, cocos2d::_ccColor3B);
    static GameSprite* fillRect(int, float, float, float, float, int, int, cocos2d::_ccColor3B);
    static GameSprite* fillRect(int, float, float, float, float, int, cocos2d::_ccColor3B);
    static GameSprite* fillRect(GameSprite*, int, float, float, float, float, int, int, cocos2d::_ccColor3B);
    static void* initString(int, std::string, float, float, float, float, cocos2d::_ccColor3B, int, int);
    static void* initString(int, std::string, float, float, float, float, cocos2d::_ccColor3B, int, int, int);
    static void* initString(int, std::string, float, float, float, float, cocos2d::_ccColor3B, int, int, int, bool);
    static void* initString(int, std::string, float, float, float, float, cocos2d::_ccColor3B, int, int, int, bool, bool);
    static StringLabelList* drawString(int, std::string, float, float, cocos2d::_ccColor3B, int, int);
    static void* drawString(int, std::string, float, float, cocos2d::_ccColor3B, int, int, int);
    static void drawStringWithOutline(int, std::string, float, float, cocos2d::_ccColor3B, cocos2d::_ccColor3B, int, float, UICacheList*, std::string, std::string);
    static void drawStringWithOutlineSub(int, std::string, float, float, cocos2d::_ccColor3B, float, UICacheList*, std::string, std::string);
    static void drawSystemWindow(int, float, float, float, float);
    static void drawSystemMessage(int, std::string, int);
    static void drawWideUseFrame(int, float, float, float, float);
    static void drawRect(int, float, float, float, float, int, cocos2d::_ccColor3B);
    static void* initStringWithAlignment(int, std::string, float, float, float, float, cocos2d::_ccColor3B, int, int, int, bool);
    static StringLabelList* drawString(int, std::string, float, float, float, float, cocos2d::_ccColor3B, int, int);
    static void* drawString(int, std::string, float, float, float, float, cocos2d::_ccColor3B, int, int, int);
    static void* drawString(int, std::string, float, float, float, float, cocos2d::_ccColor3B, int, int, int, bool);
    static StringLabelList* drawString(int, std::string, float, float, float, float, cocos2d::_ccColor3B, int, int, int, bool, bool);
    static void* drawString(int, std::string, float, float, float, float, cocos2d::_ccColor3B, int, int, int, bool, bool, bool);
    static StringLabelList* drawStringSingleLineFixLineSpace(int, std::string, float, float, cocos2d::_ccColor3B, int, int);
    static void* drawStringSingleLine(int, std::string, float, float, cocos2d::_ccColor3B, int, int, int);
    static void* drawEnclosedString(int, std::string, float, float, float, float, cocos2d::_ccColor3B, int, int, int, bool);
    // members
};
