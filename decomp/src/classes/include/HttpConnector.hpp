#pragma once
// HttpConnector: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
#include <string>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include "cocos2d.h"
#include "CCMutableArray.h"
#include "CCMutableDictionary.h"
#include <SafeInt.hpp>
class RequestData;
class ResponseParser;
class HttpConnector : public cocos2d::CCObject {
public:
    static HttpConnector* shared();
    HttpConnector();
    void start(char const*, char const*, RequestData*, ResponseParser*);
    void clear();
    void start(char const*, char const*, RequestData*, ResponseParser*, char const*);
    int count();
    void retry();
    bool isError();
    std::string getErrorMessage();
    bool isFinished();
    bool isAsync();
    bool isFinished(int);
    void setResponseParser(ResponseParser*);
    int getRetryCnt();
    void resetRetryCnt();
    int getAsyncErrCnt();
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    int m_28;
    bool m_2c;
    char _p2d[0x3];
    int m_30;
};
