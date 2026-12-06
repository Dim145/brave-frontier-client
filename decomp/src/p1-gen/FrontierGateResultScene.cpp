#include <string>

#include "cocos2d.h"

class CommonUtils
{
public:
    static std::string IntToString(int conv);
};

class StringLabelList
{
public:
    bool isRunningAction();
};

class GameScene
{
public:
    virtual ~GameScene();
    StringLabelList *getCacheStringLabelList(const std::string &key, const std::string &name);

protected:
    char m_pad8[0x338 - 8];
};

class FrontierGateResultScene : public GameScene
{
public:
    void updateStateBounusLeave();
    std::string getBonusLabelName(int index);
    void setRewardHeader(int a, int b);
    void setPoint(int index);
    bool checkActionLabel(std::string key, std::string name);

private:
    int m_state; // 0x338
};

void FrontierGateResultScene::updateStateBounusLeave()
{
    std::string key = getBonusLabelName(1) + "_key";
    std::string name = getBonusLabelName(1);
    if (!checkActionLabel(key, name)) {
        setRewardHeader(1, 2);
        setPoint(1);
        m_state = 7;
    }
}

std::string FrontierGateResultScene::getBonusLabelName(int index)
{
    return "bonus_label_" + CommonUtils::IntToString(index);
}

bool FrontierGateResultScene::checkActionLabel(std::string key, std::string name)
{
    StringLabelList *label = getCacheStringLabelList(key, name);
    if (label)
        return label->isRunningAction();
    return false;
}
