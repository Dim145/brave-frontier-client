#include <string>
#include <vector>

#include "cocos2d.h"

USING_NS_CC;

class CommonUtils
{
public:
    static int StrToInt(const std::string &str);
    static std::vector<std::string> parseList(const std::string &str, const std::string &delim);
};

class EdgeAnime
{
public:
    cocos2d::CCSize getSize(int type);
    float getAnimeX();
    float getAnimeY();
};

class UnitSkillMst
{
public:
    std::string getSkillID();
    std::string getTargetType();
    std::string getProcessID();
};

class UnitSkillLevelMst
{
public:
    std::string getProcessParam();
};

class UnitSkillLevelMstList
{
public:
    static UnitSkillLevelMstList *shared();
    UnitSkillLevelMst *getObject(std::string skillID, int lv);
};

class GameUtils
{
public:
    static void playEffectWithGroupID(int layerId, std::string effectName, cocos2d::CCRect srcRect,
                                      cocos2d::CCRect destRect, int groupID, int zOrder, int reverse);
};

class GameScene
{
public:
    virtual ~GameScene();

protected:
    char m_pad8[0x390 - 8];
};

class SummonerWeaponDescriptionScene : public GameScene
{
public:
    void playEffect(UnitSkillMst *skillMst, std::string effects);
    std::vector<std::string> getCommandParams(std::string command);

private:
    EdgeAnime *m_unitAnime;          // 0x390
    EdgeAnime *m_enemyAnime;         // 0x398
    int m_effectFrame;               // 0x3a0
    char m_pad3a4[0x448 - 0x3a4];
    cocos2d::CCPoint m_unitPos;      // 0x448
    cocos2d::CCRect m_enemyArea;     // 0x468
};

void SummonerWeaponDescriptionScene::playEffect(UnitSkillMst *skillMst, std::string effects)
{
    cocos2d::CCPoint pos = ccp(m_unitPos.x, m_unitPos.y);
    cocos2d::CCSize size = CCSizeMake(m_enemyAnime->getSize(1).width, m_enemyAnime->getSize(1).height);
    std::string effectStr = effects;
    std::string targetType = "2";
    cocos2d::CCRect destRect;

    std::vector<std::string> effectList = CommonUtils::parseList(effectStr, "@");
    for (int i = 0; i < effectList.size(); i++) {
        std::vector<std::string> groupList = CommonUtils::parseList(effectList[i], ",");
        for (int j = 0; j < groupList.size(); j++) {
            std::vector<std::string> params = CommonUtils::parseList(groupList[j], ":");
            int groupID = CommonUtils::StrToInt(params[0]);
            std::string effectName = params[1];
            int layerId = 16;
            int zOrder = 2000;
            if (params.size() >= 3) {
                int type = CommonUtils::StrToInt(params[2]);
                if (type == 2) {
                    zOrder = 50;
                    layerId = 13;
                }
                if (type == -1 || type == -2)
                    continue;
            }

            if (skillMst != NULL) {
                std::string targetTypes = skillMst->getTargetType();
                std::vector<std::string> targetList = CommonUtils::parseList(targetTypes, "@");
                if (i < targetList.size())
                    targetType = targetList[i];
                else
                    targetType = 1;
            }

            cocos2d::CCRect srcRect;
            int reverse = 0;
            if (CommonUtils::StrToInt(targetType) == 2) {
                srcRect = CCRectMake(m_enemyAnime->getAnimeX() - m_enemyAnime->getSize(1).width * 0.5f,
                                     m_enemyAnime->getAnimeY() - m_enemyAnime->getSize(1).height,
                                     m_enemyAnime->getSize(1).width, m_enemyAnime->getSize(1).height);
                destRect = CCRectMake(m_enemyArea.origin.x, m_enemyArea.origin.y,
                                      m_enemyArea.size.width * 0.5f, m_enemyArea.size.height);
            } else {
                srcRect = CCRectMake(m_unitAnime->getAnimeX() - m_unitAnime->getSize(1).width * 0.5f,
                                     m_unitAnime->getAnimeY() - m_unitAnime->getSize(1).height,
                                     m_unitAnime->getSize(1).width, m_unitAnime->getSize(1).height);
                destRect = CCRectMake(m_enemyArea.origin.x + m_enemyArea.size.width * 0.5f, m_enemyArea.origin.y,
                                      m_enemyArea.size.width * 0.5f, m_enemyArea.size.height);
                reverse = 1;
            }

            if (skillMst != NULL) {
                std::string processIDs = skillMst->getProcessID();
                std::vector<std::string> processList = CommonUtils::parseList(processIDs, "@");
                if (CommonUtils::StrToInt(processList[i]) == 13) {
                    UnitSkillLevelMst *levelMst = UnitSkillLevelMstList::shared()->getObject(skillMst->getSkillID(), 1);
                    if (levelMst != NULL) {
                        std::vector<std::string> paramList = CommonUtils::parseList(levelMst->getProcessParam(), "@");
                        std::vector<std::string> command = getCommandParams(paramList[i]);
                        int count = CommonUtils::StrToInt(command[5]);
                        int effectID = CommonUtils::StrToInt(command[6]);
                        int effectStep = CommonUtils::StrToInt(command[7]);
                        for (int k = 0; k < count; k++) {
                            GameUtils::playEffectWithGroupID(layerId, effectName, srcRect, destRect, effectID, zOrder, reverse);
                            effectID += effectStep;
                        }
                    }
                } else {
                    GameUtils::playEffectWithGroupID(layerId, effectName, srcRect, destRect, groupID, zOrder, reverse);
                }
            } else {
                GameUtils::playEffectWithGroupID(layerId, effectName, srcRect, destRect, groupID, zOrder, reverse);
            }
        }
    }
    m_effectFrame = 0;
}

std::vector<std::string> SummonerWeaponDescriptionScene::getCommandParams(std::string command)
{
    std::vector<std::string> params;
    std::string delim = ",";
    if (command.find(delim) == std::string::npos)
        delim = "&";
    params = CommonUtils::parseList(command, delim);
    params.push_back("0");
    params.push_back("0");
    params.push_back("0");
    return params;
}
