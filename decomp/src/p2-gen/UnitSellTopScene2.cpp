#include <string>

#include "cocos2d.h"
#include "CCMutableArray.h"

using namespace cocos2d;

class PlayerUnit;

class UserUnitInfo : public CCObject
{
public:
    virtual void setUserUnitID(const std::string &id);
    virtual std::string getUserUnitID() const;
    virtual void setSkillLv(int lv);
    virtual int getSkillLv() const;
    virtual void setExtraSkillLv(int lv);
    virtual int getExtraSkillLv() const;
    virtual long long getTotalHp();
    virtual long long getTotalAtk();
    virtual long long getTotalDef();
    virtual long long getTotalHeal();
    virtual bool isSummoner() const;
    virtual PlayerUnit *getPlayerUnit();
    virtual void updatePlayerUnit(int flg);
    virtual std::string getUnitID() const;
    virtual void setUnitID(std::string id);
    virtual int getUnitTypeID() const;
    virtual void setUnitTypeID(int id);
    virtual int getUnitLv() const;
    virtual void setUnitLv(int lv);
    virtual std::string getSkillID() const;
    virtual void setSkillID(std::string id);
    virtual std::string getExtraSkillID() const;
    virtual void setExtraSkillID(std::string id);
    virtual std::string getExtraPassiveSkillID() const;
    virtual void setExtraPassiveSkillID(std::string id);
    virtual std::string getExtraPassiveSkillID2() const;
    virtual void setExtraPassiveSkillID2(std::string id);
    virtual std::string getExtraPassiveSkillID3() const;
    virtual void setExtraPassiveSkillID3(std::string id);
    virtual long long getBaseHp() const;
    virtual void setBaseHp(long long v);
    virtual long long getBaseAtk() const;
    virtual void setBaseAtk(long long v);
    virtual long long getBaseDef() const;
    virtual void setBaseDef(long long v);
    virtual long long getBaseHeal() const;
    virtual void setBaseHeal(long long v);
    virtual int getAddHp() const;
    virtual void setAddHp(int v);
    virtual int getExtHp() const;
    virtual void setExtHp(int v);
    virtual int getAddAtk() const;
    virtual void setAddAtk(int v);
    virtual int getExtAtk() const;
    virtual void setExtAtk(int v);
    virtual int getAddDef() const;
    virtual void setAddDef(int v);
    virtual int getExtDef() const;
    virtual void setExtDef(int v);
    virtual int getAddHeal() const;
    virtual void setAddHeal(int v);
    virtual int getExtHeal() const;
    virtual void setExtHeal(int v);
};

class GameScene
{
public:
    const std::string &getText(const char *key);
    void changeConfirmScene(int type, const std::string &message);
    void changeConfirmScene(int type, const std::string &title, const std::string &message, bool flg);
};

class UnitSellTopScene2 : public GameScene
{
public:
    void sellCheckWindow();
    bool sellUnitRareCheck();
    bool sellUnitDoubleSphereCheck();
    bool sellUnitNaviCheck();
    void setSellUnitConfirm();

private:
    char m_pad[0x3f8];
    CCMutableArray<UserUnitInfo *> *m_sellUnitList; // 0x3f8
};

void UnitSellTopScene2::sellCheckWindow()
{
    if (sellUnitRareCheck()) {
        setSellUnitConfirm();
        return;
    }
    for (unsigned int i = 0; i < m_sellUnitList->count(); i++) {
        UserUnitInfo *unit = m_sellUnitList->getObjectAtIndex(i);
        if (unit->getExtHp() || unit->getExtAtk() || unit->getExtDef() || unit->getExtHeal()) {
            setSellUnitConfirm();
            return;
        }
    }
    if (sellUnitDoubleSphereCheck()) {
        setSellUnitConfirm();
        return;
    }
    if (sellUnitNaviCheck())
        changeConfirmScene(1, getText("NAVI_UNIT_SELL_CONFIRM_TITLE"), getText("NAVI_UNIT_SELL_CONFIRM"), true);
    else
        changeConfirmScene(1, getText("UNIT_SELL_CONFIRM"));
}
