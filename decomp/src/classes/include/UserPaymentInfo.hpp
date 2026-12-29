#pragma once
// UserPaymentInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class UserPaymentInfo : public cocos2d::CCObject {
public:
    UserPaymentInfo();
    ~UserPaymentInfo();
    void setIsPayingUser(int);
    bool getIsUserPaying();
    static UserPaymentInfo* shared();
    // members
    bool m_15;
};
