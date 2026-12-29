#pragma once
// ShopUseRequest: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
#include <BaseRequest.hpp>
class ShopUseRequest : public BaseRequest {
public:
    virtual void* getRequestID(); // 0x28
    virtual void* getEncodeKey(); // 0x40
    virtual void* getUrl(); // 0x48
    virtual void createBody(); // 0x60
    ShopUseRequest();
    ~ShopUseRequest();
    void sendAnalytics();
    void setStampSetId(int);
    void setUserUnitID(std::string);
    void setShopItemID(std::string);
    void setNextSummonerSex(int);
    // members
    int m_20;
    char _p24[0x4];
    bool m_28;
    char _p29[0xf];
    void* m_38;
    bool m_40;
    char _p41[0xf];
    void* m_50;
    int m_58;
};
