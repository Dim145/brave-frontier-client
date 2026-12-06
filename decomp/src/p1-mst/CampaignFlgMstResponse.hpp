#pragma once

#include "ResponseData.hpp"
#include "CampaignFlgMst.hpp"

class CampaignFlgMstResponse : public ResponseData
{
public:
    CampaignFlgMstResponse();
    virtual ~CampaignFlgMstResponse();

    virtual bool readParam(int line, int column, const char *key, const char *value, bool isEnd);

private:
    CampaignFlgMst *m_mst; // 0x18
};
