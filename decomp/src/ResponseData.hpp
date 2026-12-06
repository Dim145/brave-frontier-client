#pragma once

#include "cocos2d.h"

// Base of the server responses: the parser calls readParam for each field of a table row.
class ResponseData : public cocos2d::CCObject
{
public:
    ResponseData() {}
    virtual ~ResponseData();

    virtual bool readParam(int line, int column, const char *key, const char *value, bool isEnd) = 0;
};
