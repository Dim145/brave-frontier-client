#pragma once
// MarketingMediator: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameScene;
class MarketingMediator {
public:
    static MarketingMediator* shared();
    MarketingMediator();
    ~MarketingMediator();
    void setupIornSourceSdk();
    void initialiseMediator();
    void initialiseFailed();
    void setMediatorVideoAdAvailable();
    void setMediatorVideoAdNotAvailable();
    void setMediatorOfferWallAdAvailable();
    void setMediatorOfferWallNotAvailable();
    bool isAdAvailable();
    void invokeAd(int, GameScene*);
    void adInvokeStarted();
    void adInvokeCompletedCallback();
    void adInvokeFailedCallback();
    bool isOfferWallAvailable();
    void invokeOfferWall(int, GameScene*);
    void offerWallInvokeStarted();
    void offferWallInvokeCompletedCallback();
    void offerWallInvokeFailedCallback();
    bool isMediatorInitialised();
    void setUserID();
    // members
    char _p0[0x8];
    void* m_8;
    int m_10;
    int m_14;
};
