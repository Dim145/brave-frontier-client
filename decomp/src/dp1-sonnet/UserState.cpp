#include <string>
#include <vector>

void *operator new(unsigned long);

class UserUnitInfo
{
public:
    virtual ~UserUnitInfo();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual std::string getUnitID();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void b26();
    virtual void b27();
    virtual void b28();
    virtual void b29();
    virtual void b30();
    virtual void b31();
    virtual void b32();
    virtual void b33();
    virtual void b34();
    virtual void b35();
    virtual void b36();
    virtual void b37();
    virtual void b38();
    virtual void b39();
    virtual void b40();
    virtual void b41();
    virtual void b42();
    virtual void b43();
    virtual void b44();
    virtual void b45();
    virtual void b46();
    virtual void b47();
    virtual void b48();
    virtual void b49();
    virtual void b50();
    virtual void b51();
    virtual void b52();
    virtual void b53();
    virtual void b54();
    virtual void b55();
    virtual void b56();
    virtual void b57();
    virtual void b58();
    virtual void b59();
    virtual void b60();
    virtual void b61();
    virtual std::string getOtherID();
};

class UnitMst
{
public:
    int getSkillUpAdjust();
    int getCategoryNo();
};

class UnitMstList
{
public:
    static UnitMstList *shared();
    UnitMst *getObject(std::string id);
};

class UnitExtMst
{
public:
    bool getDoubleSphereTrigger();
};

class UnitExtMstList
{
public:
    static UnitExtMstList *shared();
    UnitExtMst *getObject(std::string id);
};

struct UnitArray
{
    char pad[0x18];
    std::vector<UserUnitInfo *> items;
    unsigned getCount() { return (unsigned)items.size(); }
};

class UserState;
extern UserState *UserStateInstance;
void constructUserState(UserState *p) asm("_ZN9UserStateC2Ev");

class UserState
{
public:
    UserState();
    static UserState *shared()
    {
        if (!UserStateInstance) {
            UserState *s = (UserState *)operator new(0x83a8);
            constructUserState(s);
            UserStateInstance = s;
        }
        return UserStateInstance;
    }
    UnitArray *getUserUnitList() { return m_unitList; }
    int getUserUnitListEfPoint(UserUnitInfo *unit);

    char pad[0x1d8];
    UnitArray *m_unitList;
};

int UserState::getUserUnitListEfPoint(UserUnitInfo *unit)
{
    if (!unit)
        return 0;
    UnitMst *base = UnitMstList::shared()->getObject(unit->getUnitID());
    if (!base)
        return 0;
    UnitArray *list = UserState::shared()->getUserUnitList();
    int score = 0;
    for (unsigned i = 0; i < list->getCount(); i++) {
        UserUnitInfo *u = list->items[i];
        if (!u)
            continue;
        UnitMst *mst = UnitMstList::shared()->getObject(u->getUnitID());
        if (!mst)
            continue;
        int adj = mst->getSkillUpAdjust();
        if (adj >= 1) {
            if (adj <= 4) {
                if (adj == 2)
                    score += 2;
                else
                    score += 1;
            } else if (adj == 20) {
                if (u->getUnitID().compare("750004") == 0)
                    score += 20;
                else
                    score += 5;
            } else {
                score += 5;
            }
        }
        if (unit->getOtherID() != "-1") {
            UnitExtMst *ext = UnitExtMstList::shared()->getObject(u->getUnitID());
            if (ext) {
                ext = UnitExtMstList::shared()->getObject(u->getUnitID());
                if (ext->getDoubleSphereTrigger())
                    score += 10;
            }
        }
        if (base->getCategoryNo() == mst->getCategoryNo())
            score += 5;
        if (u->getUnitID().compare("750003") == 0)
            score += 30;
        if (u->getUnitID().compare("750005") == 0)
            score += 5;
    }
    return score;
}
