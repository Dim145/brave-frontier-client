#include "cocos2d.h"
#include <string>

class SoundRequestList
{
public:
    static SoundRequestList *shared();
    void playResourceSe(std::string name);
};

class MinigameCardObject
{
public:
    void reverse();
};

class MinigameCardBoardManager
{
public:
    void exitReverseTableCardAction(cocos2d::CCNode *node, MinigameCardObject *card);
};

void MinigameCardBoardManager::exitReverseTableCardAction(cocos2d::CCNode *node, MinigameCardObject *card)
{
    SoundRequestList::shared()->playResourceSe("bf20000_se_mini_sr_card_deal.mp3");
    card->reverse();
}
