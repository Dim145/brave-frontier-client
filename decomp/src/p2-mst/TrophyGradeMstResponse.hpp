#pragma once

#include "ResponseData.hpp"
#include "TrophyGradeMst.hpp"

class TrophyGradeMstResponse : public ResponseData
{
public:
    TrophyGradeMstResponse();
    virtual ~TrophyGradeMstResponse();

    virtual bool readParam(int line, int column, const char *key, const char *value, bool isEnd);

private:
    TrophyGradeMst *m_mst; // 0x18
};
