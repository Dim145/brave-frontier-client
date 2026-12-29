#pragma once
// GuildUserGuildInfo: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GuildInfo;
class GuildJoinRequestInfo;
class GuildMemberInfo;
class GuildUserGuildInfo : public cocos2d::CCObject {
public:
    static GuildUserGuildInfo* shared();
    GuildUserGuildInfo();
    ~GuildUserGuildInfo();
    GuildInfo* getGuildInfo();
    void addGuildMemberObject(GuildMemberInfo*);
    void clearGuildMembers();
    void removeMemberObject(GuildMemberInfo*);
    int getGuildMembersCount();
    void* getGuildMemberObject(int);
    GuildMemberInfo* getGuildMemberObjectWithUserID(std::string);
    void* getGuildViceMasterObject();
    void* getGuildMasterObject();
    void addGuildJoinRequestObject(GuildJoinRequestInfo*);
    void clearGuildJoinRequests();
    int getGuildJoinRequestsCount();
    void* getGuildJoinRequestObject(int);
    void removeGuildJoinRequestWithInviteID(int);
    void setSearchTargetGuildInfo(GuildInfo*);
    void* getSearchTargetGuildInfo();
    bool isGuildLevelMax();
    bool isGuildContributionMaxed(int);
    // members
    char _p15[0x3];
    GuildInfo* m_18;
    void* m_20;
    void* m_28;
    void* m_30;
};
