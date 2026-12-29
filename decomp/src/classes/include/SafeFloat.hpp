#pragma once
#include <algorithm>
extern "C" unsigned int arc4random();
// anti-cheat float of the game: value + key, key, plain value (12 bytes, 3 of padding after the key)
class SafeFloat {
public:
    SafeFloat(float v) { int k = random() & 0xff; m_key = k; m_enc = v + k; m_val = v; }
    float get() const { return m_enc - m_key; }
    static int random() { int r; do { r = arc4random(); } while (r < 0); r = r % 120 + 2; return ((arc4random() & 1) ? -1 : 1) * r; }
    float m_enc;
    unsigned char m_key;
    float m_val;
    SafeFloat() { m_key = 0; m_enc = 0; }
};
