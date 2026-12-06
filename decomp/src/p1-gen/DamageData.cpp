#include <stdlib.h>

// Integer masked against cheating: value xored with a randomly drawn key, plus a plain copy.
class SecureInt
{
public:
    SecureInt() : m_value(0), m_key(0) {}
    SecureInt(int value)
    {
        int r;
        do {
            r = arc4random();
        } while (r < 0);
        m_key = r % 253 + 2;
        m_value = value ^ m_key;
        m_raw = value;
    }
    int get() const { return m_value ^ m_key; }

private:
    int m_value;         // +0
    unsigned char m_key; // +4
    int m_raw;           // +8
};

class DamageData
{
public:
    virtual ~DamageData();
    void setProc(int proc);

private:
    char m_pad8[0x198 - 8];
    SecureInt m_proc; // 0x198
};

void DamageData::setProc(int proc)
{
    m_proc = proc;
}
