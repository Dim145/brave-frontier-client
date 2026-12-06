#pragma once

#include <string>

#include "cocos2d.h"
#include "CCMutableArray.h"

class CampaignFlgMst : public cocos2d::CCObject
{
public:
    CampaignFlgMst();
    virtual ~CampaignFlgMst();

    std::string getMissionID();
    void setMissionID(std::string missionID);
    int getFlgType();
    void setFlgType(int flgType);
    std::string getFlgID();
    void setFlgID(std::string flgID);
    std::string getDescription();
    void setDescription(std::string description);
    int getPercent();
    void setPercents(int percent);
    int getIconType();
    void setIconType(int iconType);
    int getDispFlg();
    void setDispFlg(int dispFlg);

private:
    std::string m_missionID;   // 0x18
    int m_flgType;             // 0x30
    std::string m_flgID;       // 0x38
    std::string m_description; // 0x50
    int m_percent;             // 0x68
    int m_iconType;            // 0x6c
    int m_dispFlg;             // 0x70
};

class CampaignFlgMstList : public cocos2d::CCObject
{
public:
    static CampaignFlgMstList *shared();

    CampaignFlgMstList();
    virtual ~CampaignFlgMstList();

    void removeAllObjects();
    int getCount();
    void addObject(CampaignFlgMst *mst);
    CampaignFlgMst *getObject(int index);
    cocos2d::CCMutableArray<CampaignFlgMst *> *getList(std::string missionID);

private:
    cocos2d::CCMutableArray<CampaignFlgMst *> *m_list; // 0x18
};
