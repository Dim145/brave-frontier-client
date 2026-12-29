#pragma once
// GumiLiveManager: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class PWFacebookUser;
class enumGumiLiveLoginType;
class GumiLiveManager : public cocos2d::CCObject {
public:
    GumiLiveManager();
    static GumiLiveManager* sharedInstance();
    GumiLiveManager* init();
    void loginToGumiLiveFromNotification(cocos2d::CCObject*);
    void forgotPasswordFromNotification(cocos2d::CCObject*);
    void bindCheck(cocos2d::CCObject*);
    ~GumiLiveManager();
    // void loginToGumiLive(enumGumiLiveLoginType, cocos2d::CCDictionary*); (CCDictionary is a macro here)
    void getFriendData(cocos2d::CCMutableArray<PWFacebookUser*>*);
    std::string getRequestInProgressString();
    void setLastLoginTypeToUserDefault(enumGumiLiveLoginType);
    // bool onLoginToGumiLiveSuccessful(Json::Value&);
    // std::string getValueAsString(Json::Value&);
    void NotifyGumiLiveLoginSuccessful();
    // void onLoginToGumiLiveUnsuccessful(Json::Value&);
    // bool onLoginToGumiLiveBindCheck(Json::Value&);
    // void onLoginToGumiLiveExistData(Json::Value&);
    // void onPasswordResetSuccessful(Json::Value&);
    // void onPasswordResetUnSuccessful(Json::Value&);
    // void onFriendDataSuccessful(Json::Value&);
    void onFriendDataUnSuccessful();
    int getLastLoginTypeFromUserDefault() const;
    bool hasAttemptedFacebookLogIn();
    int hasAttemptedAppleSignIn();
    void checkGuestAccountStatusForCurrentDevice() const;
    void OnLoginConfirmationOkPressed(void*);
    void SavePreviousGumiLiveSession();
    void destroySharedInstance();
    std::string getGumiLiveApplicationID() const;
    void appendLoginCredentials(std::string&);
    void marketGoogle(std::string, std::string, std::string);
    void paymentVerified(cocos2d::CCNode*, void*);
    void marketSamsung(std::string, std::string);
    void marketAmazon(std::string, std::string, std::string);
    void marketMobogenie(std::string, std::string, std::string, std::string);
    void sendUserCountry(std::string, std::string);
    // members
    char _p15[0x3];
    int m_18;
    char _p1c[0x4];
    void* m_20;
    void* m_28;
    bool m_30;
    char _p31[0xf];
    void* m_40;
    std::string m_48;
    std::string m_60;
    std::string m_78;
    std::string m_90;
    std::string m_a8;
    int m_c0;
    char _pc4[0x4];
    std::string m_c8;
    std::string m_e0;
};
