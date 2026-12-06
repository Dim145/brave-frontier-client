class BattleUnit
{
public:
    virtual ~BattleUnit();

private:
    char m_pad8[0xbc8 - 8];
};

class ArenaUnit
{
public:
    virtual ~ArenaUnit();
    void dead(BattleUnit *unit);
};

// ArenaUnit is the second base, at 0xbc8 (thunk _ZThn3016_ of the destructor).
class ChallengeArenaRivalUnit : public BattleUnit, public ArenaUnit
{
public:
    void initDeadChild();
};

void ChallengeArenaRivalUnit::initDeadChild()
{
    dead(this);
}
