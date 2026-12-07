#include <string>
#include <vector>

class UserPartyInfo
{
public:
    bool isLeader();
    std::string getUserUnitID();
};

struct PartyArray
{
    char pad[0x18];
    std::vector<UserPartyInfo *> items;
};

class BasePartyInfoList
{
public:
    std::string getLeaderUserUnitID();
    int getCount() { return (int)m_array->items.size(); }
    UserPartyInfo *getObject(int i)
    {
        if ((unsigned)i >= (unsigned)getCount())
            return 0;
        return m_array->items[i];
    }

    char pad0[0x18];
    PartyArray *m_array;
};

std::string BasePartyInfoList::getLeaderUserUnitID()
{
    std::string id = "";
    for (int i = 0; i < getCount(); i++) {
        UserPartyInfo *p = getObject(i);
        if (p->isLeader()) {
            id = p->getUserUnitID();
            break;
        }
    }
    return id;
}
