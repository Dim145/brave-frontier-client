#include "cocos2d.h"

class SPChallengeRankingScene : public cocos2d::CCNode
{
public:
    void loadFiles();

private:
    char m_pad[0x174 - sizeof(cocos2d::CCNode)];
    unsigned int m_a : 14;
    unsigned int m_loaded : 1;
    unsigned int m_rest : 17;
};

void SPChallengeRankingScene::loadFiles()
{
    m_loaded = 0;
}
