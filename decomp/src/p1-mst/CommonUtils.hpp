#pragma once

#include <string>

// Just what the MST tables call.
class CommonUtils
{
public:
    static std::string IntToString(int conv);
    static int StrToInt(const char *str);
};
