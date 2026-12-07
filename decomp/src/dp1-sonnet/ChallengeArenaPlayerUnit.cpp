#include <string>

extern "C" unsigned int arc4random(void);

class UnitMst
{
public:
    std::string getBadStateResists();
    std::string getHpDispPos();
    std::string getExtraPassiveSkillID();
};

class UnitMstList
{
public:
    static UnitMstList *shared();
    UnitMst *getObject(std::string id);
};

class FriendInfoList
{
public:
    static FriendInfoList *shared();
    bool existTypeOK(std::string id);
};

class UserUnitInfoBase
{
public:
    virtual ~UserUnitInfoBase();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual const std::string & s6();
    virtual void s7();
    virtual int s8();
    virtual void s9();
    virtual int s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual std::string s18();
    virtual void s19();
    virtual int s20();
    virtual void s21();
    virtual int s22();
    virtual void s23();
    virtual std::string s24();
    virtual void s25();
    virtual std::string s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual long long s34();
    virtual void s35();
    virtual long long s36();
    virtual void s37();
    virtual long long s38();
    virtual void s39();
    virtual long long s40();
    virtual void s41();
    virtual int s42();
    virtual void s43();
    virtual int s44();
    virtual void s45();
    virtual int s46();
    virtual void s47();
    virtual int s48();
    virtual void s49();
    virtual int s50();
    virtual void s51();
    virtual int s52();
    virtual void s53();
    virtual int s54();
    virtual void s55();
    virtual int s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual std::string s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual std::string s64();
    bool isHaveExtraSkill();
    bool isHaveUltimateSkill(std::string a, std::string b, int c);
    std::string getUltimateSkillID(std::string id);
};

class ReinforcementInfo : public UserUnitInfoBase
{
public:
    std::string getUserID();
};

class BattleUnit
{
public:
    virtual ~BattleUnit();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void u5();
    virtual void u6();
    virtual void u7();
    virtual void u8();
    virtual void u9();
    virtual void u10();
    virtual void u11();
    virtual void u12();
    virtual void u13();
    virtual void u14();
    virtual void u15();
    virtual void u16();
    virtual void u17();
    virtual void u18();
    virtual void u19();
    virtual void u20();
    virtual void u21();
    virtual void u22();
    virtual void u23();
    virtual void u24();
    virtual void u25();
    virtual void u26();
    virtual void u27();
    virtual void u28();
    virtual void u29();
    virtual void u30();
    virtual void u31();
    virtual void u32();
    virtual void u33();
    virtual void u34();
    virtual void u35();
    virtual void u36();
    virtual void u37();
    virtual void u38();
    virtual void u39();
    virtual void u40();
    virtual void u41();
    virtual void u42();
    virtual void u43();
    virtual void u44();
    virtual void u45();
    virtual void u46();
    virtual void u47();
    virtual void u48();
    virtual void u49();
    virtual void u50();
    virtual void u51();
    virtual void u52();
    virtual void u53();
    virtual void u54();
    virtual void u55();
    virtual void u56();
    virtual void u57();
    virtual void u58();
    virtual void u59();
    virtual void u60();
    virtual void u61();
    virtual void u62();
    virtual void u63();
    virtual void u64();
    virtual void u65();
    virtual void u66();
    virtual void u67();
    virtual void u68();
    virtual void u69();
    virtual void u70();
    virtual void u71();
    virtual void u72();
    virtual void u73();
    virtual void u74();
    virtual void u75();
    virtual void u76();
    virtual void u77();
    virtual void u78();
    virtual void u79();
    virtual void u80();
    virtual void u81();
    virtual void u82();
    virtual void u83();
    virtual void u84();
    virtual void u85();
    virtual void u86();
    virtual void u87();
    virtual void u88();
    virtual void u89();
    virtual void u90();
    virtual void u91();
    virtual void u92();
    virtual void u93();
    virtual void u94();
    virtual void u95();
    virtual void u96();
    virtual void u97();
    virtual void u98();
    virtual void u99();
    virtual void u100();
    virtual void u101();
    virtual void u102();
    virtual void u103();
    virtual void u104();
    virtual void u105();
    virtual void u106();
    virtual void u107();
    virtual void u108();
    virtual void u109();
    virtual void u110();
    virtual void u111();
    virtual void u112();
    virtual void u113();
    virtual void u114();
    virtual void u115();
    virtual void u116();
    virtual void u117();
    virtual void u118();
    virtual void u119();
    virtual void u120();
    virtual void u121();
    virtual void u122();
    virtual void u123();
    virtual void u124();
    virtual void u125();
    virtual void u126();
    virtual void u127();
    virtual void u128();
    virtual void u129();
    virtual void u130();
    virtual void u131();
    virtual void u132();
    virtual void u133();
    virtual void u134();
    virtual void u135();
    virtual void u136();
    virtual void u137();
    virtual void u138();
    virtual void u139();
    virtual void u140();
    virtual void u141();
    virtual void u142();
    virtual void u143();
    virtual void u144();
    virtual void u145();
    virtual void u146();
    virtual void u147();
    virtual void u148();
    virtual void u149();
    virtual void u150();
    virtual void u151();
    virtual void u152();
    virtual void u153();
    virtual void u154();
    virtual void u155();
    virtual void u156();
    virtual void u157();
    virtual void u158();
    virtual void u159();
    virtual void u160();
    virtual void u161();
    virtual void u162();
    virtual void u163();
    virtual void u164();
    virtual void u165();
    virtual void u166();
    virtual void u167();
    virtual void u168();
    virtual void notify(int v);
    void removeSkillList();
    void setOverDriveFlg(bool f);
    void setBadStateResists(std::string s);
    void setStateIconPoint(std::string s);
    void setUnitSkill(UnitMst *m, std::string id, int lv);
    void setUnitExtraSkill(UnitMst *m, std::string id, int lv);
    void setUnitUltimateSkill(UnitMst *m, std::string id, int lv);
    void setBaseHp(long long v);
    void setBaseAtk(long long v);
    void setBaseDef(long long v);
    void setBaseHeal(long long v);
    void setAddHp(long long v);
    void setAddAtk(long long v);
    void setAddDef(long long v);
    void setAddHeal(long long v);
    void setExtHp(long long v);
    void setExtAtk(long long v);
    void setExtDef(long long v);
    void setExtHeal(long long v);
    void setEquipItemID(std::string s);
    void setEquipItemID2(std::string s);
    long long getTotalMaxHp();
    void setHp(long long v);
    void setExtraPassiveSkillID(std::string s);
    void setIsReinforcement(bool b);
};

struct Prot
{
    int enc;
    unsigned char key;
    int plain;

    Prot(int v)
    {
        int r;
        do {
            r = (int)arc4random();
        } while (r < 0);
        unsigned char k = (unsigned char)(r % 253 + 2);
        key = k;
        enc = v ^ k;
        plain = v;
    }
};

class ChallengeArenaPlayerUnit : public BattleUnit
{
public:
    void initializeStatus(ReinforcementInfo *info);

    char pad0[0x200 - 8];
    Prot m_p0;
    Prot m_p1;
    int m_218;
    char pad1[0x220 - 0x21c];
    long long m_z[3];
    char pad2[0x328 - 0x238];
    Prot m_p2;
    bool m_334;
    char pad3[0xa90 - 0x335];
    std::string m_str;
    char pad4[0xdc0 - 0xaa8];
    UnitMst *m_mst;
    char pad5[0xe48 - 0xdc8];
    int m_e48;
};

void ChallengeArenaPlayerUnit::initializeStatus(ReinforcementInfo *info)
{
    removeSkillList();
    m_z[0] = 0;
    m_z[1] = 0;
    m_z[2] = 0;
    m_p0 = Prot(0);
    m_p1 = Prot(0);
    m_218 = 0;
    setOverDriveFlg(false);
    m_mst = UnitMstList::shared()->getObject(info->s18());
    if (m_mst) {
        setBadStateResists(m_mst->getBadStateResists());
        setStateIconPoint(m_mst->getHpDispPos());
        setUnitSkill(m_mst, info->s24(), info->s8());
        if (info->isHaveExtraSkill())
            setUnitExtraSkill(m_mst, info->s26(), info->s10());
        if (info->isHaveUltimateSkill(info->s18(), info->s26(), info->s10()))
            setUnitUltimateSkill(m_mst, info->getUltimateSkillID(info->s18()), 1);
        m_str = info->s6();
        m_e48 = info->s20();
        int v = info->s22();
        m_p2 = Prot(v);
        setBaseHp(info->s34());
        setBaseAtk(info->s36());
        setBaseDef(info->s38());
        setBaseHeal(info->s40());
        setAddHp(info->s42());
        setAddAtk(info->s46());
        setAddDef(info->s50());
        setAddHeal(info->s54());
        setExtHp(info->s44());
        setExtAtk(info->s48());
        setExtDef(info->s52());
        setExtHeal(info->s56());
        setEquipItemID(info->s60());
        setEquipItemID2(info->s64());
        setHp(getTotalMaxHp());
        notify(info->s22());
        setExtraPassiveSkillID(m_mst->getExtraPassiveSkillID());
        setIsReinforcement(true);
        if (FriendInfoList::shared()->existTypeOK(info->getUserID()))
            m_334 = true;
    }
}
