#include <string.h>

#include "CampaignFlgMstResponse.hpp"
#include "CommonUtils.hpp"

CampaignFlgMstResponse::CampaignFlgMstResponse()
{
}

CampaignFlgMstResponse::~CampaignFlgMstResponse()
{
}

bool CampaignFlgMstResponse::readParam(int line, int column, const char *key, const char *value, bool isEnd)
{
    if (column == 0)
    {
        if (line == 0)
            CampaignFlgMstList::shared()->removeAllObjects();
        m_mst = new CampaignFlgMst();
    }

    if (!strcmp(key, "j28VNcUW"))
        m_mst->setMissionID(value);
    if (!strcmp(key, "ky1xsH0h"))
        m_mst->setFlgType(CommonUtils::StrToInt(value));
    if (!strcmp(key, "NML08EGS"))
        m_mst->setFlgID(value);
    if (!strcmp(key, "ug9xV4Fz"))
        m_mst->setPercents(CommonUtils::StrToInt(value));
    if (!strcmp(key, "qp37xTDh"))
        m_mst->setDescription(value);
    if (!strcmp(key, "97yTNbfr"))
        m_mst->setIconType(CommonUtils::StrToInt(value));
    if (!strcmp(key, "Ufm6c7RA"))
        m_mst->setDispFlg(CommonUtils::StrToInt(value));

    if (isEnd)
        CampaignFlgMstList::shared()->addObject(m_mst);

    return true;
}
