#pragma once
// DungeonMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DungeonMst : public cocos2d::CCObject {
public:
    virtual std::string getNeedSubjectID() const; // 0x28
    virtual void setNeedSubjectID(std::string); // 0x30
    virtual std::string getNeedAppearID() const; // 0x38
    virtual void setNeedAppearID(std::string); // 0x40
    virtual std::string getNeedAppearType() const; // 0x48
    virtual void setNeedAppearType(std::string); // 0x50
    DungeonMst();
    ~DungeonMst();
    std::string getBattleImage();
    std::string getBattleBgImg();
    std::string getDungeonID();
    void setDungeonID(std::string);
    std::string getDungeonName();
    void setDungeonName(std::string);
    void setLandID(std::string);
    std::string getLandID();
    std::string getAreaID();
    void setAreaID(std::string);
    int getDungeonType();
    void setDungeonType(int);
    int getDispOrder();
    void setDispOrder(int);
    void setBattleBgImg(std::string);
    std::string getThumImg();
    void setThumImg(std::string);
    float getPosX();
    void setPosX(float);
    float getPosY();
    void setPosY(float);
    std::string getNeedMissionID();
    void setNeedMissionID(std::string);
    std::string getDescription();
    void setDescription(std::string);
    std::string getImgIcon();
    void setImgIcon(std::string);
    std::string getStartScript();
    void setStartScript(std::string);
    std::string getEndScript();
    void setEndScript(std::string);
    void parseNeedAppearParam(std::string);
    // members
    char _p15[0x3];
    std::string m_18;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    std::string m_48;
    std::string m_60;
    int m_78;
    int m_7c;
    std::string m_80;
    std::string m_98;
    float m_b0;
    float m_b4;
    std::string m_b8;
    bool m_d0;
    char _pd1[0xf];
    void* m_e0;
    std::string m_e8;
    std::string m_100;
    std::string m_118;
    std::string m_130;
    std::string m_148;
    std::string m_160;
};
