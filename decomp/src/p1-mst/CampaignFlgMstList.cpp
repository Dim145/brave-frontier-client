#include "CampaignFlgMst.hpp"

// In the game, CampaignFlgMst::getMissionID is called, not inlined: getList is therefore not
// compiled with the methods of CampaignFlgMst (see StampSetMstList.cpp). It lives here, apart from
// src/CampaignFlgMst.cpp, which only got its declaration.
cocos2d::CCMutableArray<CampaignFlgMst *> *CampaignFlgMstList::getList(std::string missionID)
{
    cocos2d::CCMutableArray<CampaignFlgMst *> *list = new cocos2d::CCMutableArray<CampaignFlgMst *>();

    int count = m_list->count();
    for (int i = 0; i < count; i++)
    {
        CampaignFlgMst *mst = m_list->getObjectAtIndex(i);
        if (mst != NULL)
        {
            if (mst->getMissionID() == missionID)
                list->addObject(mst);
        }
    }

    return list;
}
