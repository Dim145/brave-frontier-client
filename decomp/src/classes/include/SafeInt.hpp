#pragma once
// Anti-cheat integer of the game, 12 bytes: value xored with a random key, the key, 3 bytes of padding, the plain value.
// The implicit copy also copies the 3 uninitialised padding bytes (ldrh + ldrb in the binary).
extern "C" unsigned int arc4random();
class SafeInt {
public:
    SafeInt() { m_key = 0; m_enc = 0; }
    SafeInt(int v) { set(v); }
    void zero() { m_key = 0; m_enc = 0; }
    void set(int v) { m_val = v; m_key = random(); m_enc = v ^ m_key; }
    static unsigned char random() { int r; do { r = arc4random(); } while (r < 0); return r % 253 + 2; }
    int get() const { return m_enc ^ m_key; }
    int m_enc;
    unsigned char m_key;
    int m_val;
};
