#pragma once
// SuperAnimEx: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class BaseScene;
class SuperAnimEx : public cocos2d::CCNode {
public:
    virtual void setVisible(bool); // 0xc8
    virtual void getDisplayedColor(); // 0x228
    virtual void getDisplayedOpacity(); // 0x230
    virtual bool isCascadeColorEnabled(); // 0x238
    virtual void setCascadeColorEnabled(bool); // 0x240
    virtual void updateDisplayedColor(cocos2d::_ccColor3B const&); // 0x248
    virtual bool isCascadeOpacityEnabled(); // 0x250
    virtual void setCascadeOpacityEnabled(bool); // 0x258
    virtual void updateDisplayedOpacity(unsigned char); // 0x260
    virtual unsigned char getOpacity(); // 0x268
    virtual void setOpacity(unsigned char); // 0x270
    virtual cocos2d::_ccColor3B const& getColor(); // 0x278
    virtual void setColor(cocos2d::_ccColor3B const&); // 0x280
    virtual bool isOpacityModifyRGB(); // 0x288
    virtual void setOpacityModifyRGB(bool); // 0x290
    virtual void OnAnimSectionEnd(int, std::string); // 0x298
    virtual void _v91(); // 0x2d8
    virtual void _v92(); // 0x2e0
    virtual void _v93(); // 0x2e8
    virtual void _v94(); // 0x2f0
    SuperAnimEx();
    ~SuperAnimEx();
    void create(std::string, int);
    void process();
    int PlaySection(std::string, bool);
    bool isLoop();
    void remove();
    int getWaitFrame();
    float setWaitFrame(int);
    void setMngID(std::string);
    std::string getMngID();
    void setLayerID(int);
    void setLayerID(int, int);
    bool getIsCharacter();
    void setPosition(float, float);
    void setZorder(int);
    int getZorder();
    bool isFinished();
    void setEnable(bool);
    bool isEnable();
    void setAutoRemoveFlg(bool);
    bool isDeleteFinished();
    void deleteAnime();
    BaseScene* deleteAnime(bool);
    void setBlendAnim(SuperAnimEx*);
    void setScale(float);
    void stop();
    void restart();
    void setAnimeType(std::string);
    std::string getAnimeType();
    std::string getPath();
    float getAnmX();
    float getAnmY();
    void animPause();
    void animResume();
    void setIsCharacter(bool);
    int create2(std::string, int);
    // members
    char _p160[0xa8];
    void* m_208;
    int m_210;
    bool m_214;
    char _p215[0x3];
    std::string m_218;
    int m_230;
    int m_234;
    int m_238;
    char _p23c[0x4];
    std::string m_240;
    bool m_258;
    bool m_259;
    bool m_25a;
    bool m_25b;
    bool m_25c;
    bool m_25d;
    bool m_25e;
    char _p25f[0x1];
    std::string m_260;
    void* m_278;
    float m_280;
    float m_284;
};
