#include <string>

#include "cocos2d.h"

class EdgeAnime : public cocos2d::CCObject
{
};

class EdgeAnimeList
{
public:
    static EdgeAnimeList *shared();
    void removeAnime(EdgeAnime *anime);
};

class SuperAnimEx : public cocos2d::CCObject
{
public:
    void setEnable(bool enable);
};

class BattleObject : public cocos2d::CCObject
{
public:
    virtual ~BattleObject();

protected:
    char m_pad18[0x160 - 0x18];
};

class BattleTreasure : public BattleObject
{
public:
    virtual ~BattleTreasure();

private:
    cocos2d::CCObject *m_dropItems; // 0x160
    EdgeAnime *m_treasureAnime;     // 0x168
    EdgeAnime *m_touchAnime;        // 0x170
    char m_pad178[8];
    cocos2d::CCObject *m_mimicInfo; // 0x180
    std::string m_strParm;          // 0x188
    SuperAnimEx *m_superAnim;       // 0x1a0
};

BattleTreasure::~BattleTreasure()
{
    m_dropItems->release();
    EdgeAnimeList::shared()->removeAnime(m_treasureAnime);
    EdgeAnimeList::shared()->removeAnime(m_touchAnime);
    CC_SAFE_RELEASE(m_treasureAnime);
    CC_SAFE_RELEASE(m_touchAnime);
    if (m_superAnim) {
        m_superAnim->setEnable(false);
        m_superAnim->release();
    }
    CC_SAFE_RELEASE(m_mimicInfo);
}
