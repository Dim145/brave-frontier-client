#include <list>
#include <ctime>

struct Payload
{
    virtual void slot0();
    virtual ~Payload();
};

class UserAchievementSubjectInfoList
{
public:
    struct Data
    {
        int id;
        Payload *a;
        Payload *b;
        ~Data()
        {
            delete b;
            delete a;
        }
    };

    void removeDataObject(int id);

    char pad0[0x18];
    std::list<Data *> m_list;
    char pad1[0x30 - 0x18 - sizeof(std::list<Data *>)];
    clock_t m_time;
};

void UserAchievementSubjectInfoList::removeDataObject(int id)
{
    for (std::list<Data *>::iterator it = m_list.begin(); it != m_list.end(); ++it) {
        Data *d = *it;
        if (d->id == id) {
            delete d;
            m_list.remove(*it);
        }
    }
    m_time = clock();
}
