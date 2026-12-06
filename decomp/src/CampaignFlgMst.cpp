#include "CampaignFlgMst.hpp"
#include "TextManager.hpp"

CampaignFlgMstList *CampaignFlgMstListInstance = NULL;

CampaignFlgMst::CampaignFlgMst()
{
    m_missionID = "";
    m_flgType = 0;
    m_flgID = "";
    m_description = "";
    m_percent = 0;
    m_iconType = 0;
    m_dispFlg = 0;
}

CampaignFlgMst::~CampaignFlgMst()
{
}

std::string CampaignFlgMst::getMissionID() { return m_missionID; }
void CampaignFlgMst::setMissionID(std::string missionID) { m_missionID = missionID; }
int CampaignFlgMst::getFlgType() { return m_flgType; }
void CampaignFlgMst::setFlgType(int flgType) { m_flgType = flgType; }
std::string CampaignFlgMst::getFlgID() { return m_flgID; }
void CampaignFlgMst::setFlgID(std::string flgID) { m_flgID = flgID; }

std::string CampaignFlgMst::getDescription()
{
    return TextManager::shared()->getMstText("MST_GRANDMISSION_FLG_" + m_flgID + "_DESC", m_description);
}

void CampaignFlgMst::setDescription(std::string description) { m_description = description; }
int CampaignFlgMst::getPercent() { return m_percent; }
void CampaignFlgMst::setPercents(int percent) { m_percent = percent; }
int CampaignFlgMst::getIconType() { return m_iconType; }
void CampaignFlgMst::setIconType(int iconType) { m_iconType = iconType; }
int CampaignFlgMst::getDispFlg() { return m_dispFlg; }
void CampaignFlgMst::setDispFlg(int dispFlg) { m_dispFlg = dispFlg; }

CampaignFlgMstList *CampaignFlgMstList::shared()
{
    if (!CampaignFlgMstListInstance)
        CampaignFlgMstListInstance = new CampaignFlgMstList();
    return CampaignFlgMstListInstance;
}

CampaignFlgMstList::CampaignFlgMstList()
{
    m_list = new cocos2d::CCMutableArray<CampaignFlgMst *>();
}

CampaignFlgMstList::~CampaignFlgMstList()
{
}

void CampaignFlgMstList::removeAllObjects() { m_list->removeAllObjects(); }
int CampaignFlgMstList::getCount() { return m_list->count(); }

void CampaignFlgMstList::addObject(CampaignFlgMst *mst)
{
    mst->autorelease();
    m_list->addObject(mst);
}

CampaignFlgMst *CampaignFlgMstList::getObject(int index) { return m_list->getObjectAtIndex(index); }
