#pragma once

#include "ResponseData.hpp"
#include "StampSetMst.hpp"

class StampSetMstResponse : public ResponseData
{
public:
    StampSetMstResponse();
    virtual ~StampSetMstResponse();

    virtual bool readParam(int line, int column, const char *key, const char *value, bool isEnd);

private:
    StampSetMst *m_mst; // 0x18
};
