#pragma once

#include <string>

#include "cocos2d.h"
#include "CCMutableArray.h"
#include "CCMutableDictionaryP1.h"

class StampSetMst : public cocos2d::CCObject
{
public:
    StampSetMst();
    virtual ~StampSetMst();

    void setStampSetId(int stampSetId);
    int getStampSetId();
    void setStampSetName(std::string stampSetName);
    std::string getStampSetName();
    void setThumImg(std::string thumImg);
    std::string getThumImg();
    void setUseBraveCoin(std::string useBraveCoin);
    std::string getUseBraveCoin();
    void setInitialUsableFlg(std::string initialUsableFlg);
    bool getInitialUsableFlg();

private:
    int m_stampSetId;               // 0x18
    std::string m_stampSetName;     // 0x20
    std::string m_thumImg;          // 0x38
    std::string m_useBraveCoin;     // 0x50
    std::string m_initialUsableFlg; // 0x68
};

class StampSetMstList : public cocos2d::CCObject
{
public:
    static StampSetMstList *shared();

    StampSetMstList();
    virtual ~StampSetMstList();

    void addObject(StampSetMst *mst);
    void removeAllObjects();
    int getCount();
    StampSetMst *getObject(std::string key);
    StampSetMst *getObjectAtIndex(int index);
    cocos2d::CCMutableArray<StampSetMst *> *getObjectList();

private:
    cocos2d::CCMutableDictionary<std::string, StampSetMst *> *m_dict; // 0x18
};
