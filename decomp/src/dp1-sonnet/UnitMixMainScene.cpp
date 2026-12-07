#include "cocos2d.h"
#include <string>

class UserUnitInfo
{
public:
    virtual ~UserUnitInfo();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual const std::string &getUnitIDRef();
};

class GameUtils
{
public:
    static int isBbUp(UserUnitInfo *a, UserUnitInfo *b);
    static int bbUpTypeFeChange(int type, UserUnitInfo *a, UserUnitInfo *b);
};

extern bool FUNC_UNIT_VIRTUALLY;

class LayoutCache
{
public:
    float getX();
    float getY();
    float getWidth();
    float getHeight();
};

class LayoutCacheList
{
public:
    LayoutCache *getObject(std::string key);
};

// The client's CCSprite has two more virtuals before the texture setter than our headers.
struct SpriteSlots
{
    virtual ~SpriteSlots();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void setTextureAt85(cocos2d::CCTexture2D *tex);
};

class GameSprite : public cocos2d::CCSprite
{
public:
    GameSprite();
    void setPosition(float x, float y);
    char padGS[0x358 - sizeof(cocos2d::CCSprite)];
};

class GameLayer
{
public:
    static GameLayer *shared();
    void addChild(int a, int b, cocos2d::CCNode *node);
};

class CommonUtils
{
public:
    static cocos2d::CCTexture2D *getTextureForResource(const std::string &name);
};

class GameScene
{
public:
    virtual ~GameScene();
    cocos2d::CCSpriteBatchNode *getCacheBatchNode(const std::string &a, const std::string &b);
    void setCacheBatchNode(const std::string &a, const std::string &b, cocos2d::CCSpriteBatchNode *node);
    GameSprite *getCacheSprite(const std::string &a, const std::string &b);
    void setCacheSprite(const std::string &a, const std::string &b, GameSprite *sprite);
    char pad[0x208 - 8];
};

class UnitMixMainScene : public GameScene
{
public:
    void setBbUp(std::string key, UserUnitInfo *unit);

    LayoutCacheList *m_layouts;
    char pad1[0x340 - 0x210];
    UserUnitInfo *m_baseUnit;
};

void UnitMixMainScene::setBbUp(std::string key, UserUnitInfo *unit)
{
    int type = GameUtils::isBbUp(m_baseUnit, unit);
    if (FUNC_UNIT_VIRTUALLY)
        type = GameUtils::bbUpTypeFeChange(type, m_baseUnit, unit);
    if (type == 0)
        return;
    LayoutCache *layout = m_layouts->getObject(key);
    std::string batchKey;
    if (type == 1)
        batchKey = "BBUPbatch1";
    switch (type) {
    case 2: batchKey = "BBUPbatch2"; break;
    case 3: batchKey = "DoubleSphere"; break;
    case 4: batchKey = "ParamUpHp"; break;
    case 5: batchKey = "ParamUpAtk"; break;
    case 6: batchKey = "ParamUpDef"; break;
    case 7: batchKey = "ParamUpHeal"; break;
    case 8: batchKey = "ParamUpAll"; break;
    case 9: batchKey = "ExSkillGive"; break;
    case 10: batchKey = "ExSkillAbs"; break;
    case 11: batchKey = "FEUPMaybe"; break;
    case 12: batchKey = "FEUPCertainty"; break;
    default:
        if (type == 10001)
            batchKey = "SPMAXUP_OMNIEMPEROR";
        else if (type == 10002)
            batchKey = "DBBFuseUnlock";
        else if (type >= 10010 && type <= 10016)
            batchKey = "UnitTypeChange";
        break;
    }
    cocos2d::CCSpriteBatchNode *batch = getCacheBatchNode(batchKey, std::string());
    if (!batch) {
        std::string icon;
        if (type == 1)
            icon = "bbup1_icon.png";
        switch (type) {
        case 2: icon = "bbup2_icon.png"; break;
        case 3: icon = "s_frame_icon.png"; break;
        case 4: icon = "hpup_icon.png"; break;
        case 5: icon = "attackup_icon.png"; break;
        case 6: icon = "defenseup_icon.png"; break;
        case 7: icon = "recoveryup_icon.png"; break;
        case 8: icon = "allup_icon.png"; break;
        case 9: icon = "ex_learning_icon.png"; break;
        case 10: icon = "ex_extraction_icon.png"; break;
        case 11: icon = "spup1_icon.png"; break;
        case 12: icon = "spup2_icon.png"; break;
        default:
            if (type == 10001)
                icon = "spmaxup_icon.png";
            else if (type == 10002)
                icon = "dbb_unlock_icon.png";
            else if (type >= 10010 && type <= 10016)
                icon = "type_change_icon.png";
            break;
        }
        batch = cocos2d::CCSpriteBatchNode::createWithTexture(CommonUtils::getTextureForResource(icon), 29);
        GameLayer::shared()->addChild(14, 1000, batch);
        setCacheBatchNode(batchKey, std::string(), batch);
    }
    std::string k1 = "bbup" + unit->getUnitIDRef() + "key";
    std::string k2 = "bbup" + unit->getUnitIDRef();
    if (!getCacheSprite(k1, k2)) {
        GameSprite *spr = new GameSprite();
        ((SpriteSlots *)spr)->setTextureAt85(batch->getTexture());
        batch->addChild(spr);
        spr->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.5f));
        float x = layout->getX() + layout->getWidth() * 0.5f;
        float y = layout->getY() + layout->getHeight() * 0.5f + 15.0f;
        spr->setPosition(x, y);
        setCacheSprite(k1, k2, spr);
    }
}
