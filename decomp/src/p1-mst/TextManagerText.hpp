#pragma once

#include <string>

#include "cocos2d.h"

// TextManager with getText (src/TextManager.hpp only has getMstText).
class TextManager : public cocos2d::CCObject
{
public:
    static TextManager *shared();

    const std::string &getText(const std::string &key);
    const std::string &getMstText(const std::string &key, const std::string &fallback);
};
