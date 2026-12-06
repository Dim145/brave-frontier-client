#include "cocos2d.h"
#include "CCMutableArray.h"
#include "p1-mst/CCMutableDictionaryP1.h"

class GuildRaidRoomGuardianPart : public cocos2d::CCObject
{
};

class GuildRaidRoomGuardianPartList : public cocos2d::CCObject
{
public:
    void removeAllObjects();

private:
    cocos2d::CCMutableDictionary<int, GuildRaidRoomGuardianPart *> *m_dict; // 0x18
};

void GuildRaidRoomGuardianPartList::removeAllObjects()
{
    m_dict->removeAllObjects();
}
