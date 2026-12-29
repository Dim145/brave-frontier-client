#pragma once
// DungeonKeyMst: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class DungeonKeyMst : public cocos2d::CCObject {
public:
    class UsagePattern;
    class UsagePattern : public cocos2d::CCObject {
    public:
        virtual ~UsagePattern();
        virtual int getNum() const; // 0x28
        virtual void setNum(int); // 0x30
        virtual int getEventNum() const; // 0x38
        virtual void setEventNum(int); // 0x40
        virtual std::string getMissionIDList() const; // 0x48
        virtual void setMissionIDList(std::vector<std::string, std::allocator<std::string > >); // 0x50
        // members
        char _p15[0x3];
        int m_18;
        int m_1c;
        std::string m_20;
        bool m_38;
        char _p39[0xf];
        void* m_48;
    };
    virtual std::string getIconImg() const; // 0x28
    virtual void setIconImg(std::string); // 0x30
    DungeonKeyMst();
    ~DungeonKeyMst();
    void setDungeonKeyID(std::string);
    std::string getDungeonKeyID();
    void setDungeonKeyName(std::string);
    std::string getDungeonKeyName();
    void setDungeonID(std::string);
    std::string getDungeonID();
    void setThumImg(std::string);
    std::string getThuImg();
    void setOpenImg(std::string);
    std::string getOpenImg();
    void setCloseImg(std::string);
    std::string getCloseImg();
    void setLimitSec(int);
    int getLimitSec();
    void setPossessionLimit(int);
    int getPossessionLimit();
    void setDistributeCnt(int);
    int getDistributeCnt();
    void setUsagePattern(std::string);
    std::string getUsagePattern();
    void setDistributeFlg(std::string);
    bool getDistributeFlg();
    void setState(int);
    int getState();
    void createUsagePatternList(cocos2d::CCMutableArray<DungeonKeyMst::UsagePattern*>*);
    bool isParade() const;
    // members
    char _p15[0x3];
    std::string m_18;
    std::string m_30;
    bool m_48;
    char _p49[0xf];
    void* m_58;
    std::string m_60;
    std::string m_78;
    std::string m_90;
    std::string m_a8;
    SafeInt m_c0;
    SafeInt m_cc;
    SafeInt m_d8;
    char _pe4[0x4];
    std::string m_e8;
    bool m_100;
    char _p101[0x3];
    int m_104;
};
