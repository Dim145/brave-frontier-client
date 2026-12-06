#include <string.h>

#include "TrophyGradeMstResponse.hpp"
#include "CommonUtils.hpp"

TrophyGradeMstResponse::TrophyGradeMstResponse()
{
}

TrophyGradeMstResponse::~TrophyGradeMstResponse()
{
}

bool TrophyGradeMstResponse::readParam(int line, int column, const char *key, const char *value, bool isEnd)
{
    if (column == 0)
    {
        if (line == 0)
            TrophyGradeMstList::shared()->removeAllObjects();
        m_mst = new TrophyGradeMst();
    }

    if (!strcmp(key, "ARn3u96q"))
        m_mst->setTrophyGradeID(value);
    if (!strcmp(key, "0xkdJSX7"))
        m_mst->setTrophyID(value);
    if (!strcmp(key, "Moub12sU"))
        m_mst->setGrade(CommonUtils::StrToInt(value));
    if (!strcmp(key, "nVI70ie2"))
        m_mst->setClearCond(CommonUtils::StrToInt(value));

    if (isEnd)
        TrophyGradeMstList::shared()->addObject(m_mst);

    return true;
}
