#pragma once

#include <string>

// Just what the decompiled functions call; extend as needed.
class CommonUtils
{
public:
    static std::string IntToString(int conv);
    static int StrToInt(const char *str);
};
