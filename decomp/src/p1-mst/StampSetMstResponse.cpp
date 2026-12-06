#include <string.h>

#include "StampSetMstResponse.hpp"
#include "CommonUtils.hpp"

StampSetMstResponse::StampSetMstResponse()
{
}

StampSetMstResponse::~StampSetMstResponse()
{
}

bool StampSetMstResponse::readParam(int line, int column, const char *key, const char *value, bool isEnd)
{
    if (column == 0)
    {
        if (line == 0)
            StampSetMstList::shared()->removeAllObjects();
        m_mst = new StampSetMst();
    }

    if (!strcmp(key, "rA9jDCP5"))
        m_mst->setStampSetId(CommonUtils::StrToInt(value));
    if (!strcmp(key, "mdAfte54"))
        m_mst->setStampSetName(value);
    if (!strcmp(key, "M2cv6dum"))
        m_mst->setThumImg(value);
    if (!strcmp(key, "03UGMHxF"))
        m_mst->setUseBraveCoin(value);
    if (!strcmp(key, "CRfnmT13"))
        m_mst->setInitialUsableFlg(value);

    if (isEnd)
        StampSetMstList::shared()->addObject(m_mst);

    return true;
}
