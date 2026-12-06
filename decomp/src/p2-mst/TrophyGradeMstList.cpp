#include "TrophyGradeMst.hpp"

// In the game, the list is in its own file: the accessors of TrophyGradeMst
// (getTrophyGradeID, getTrophyID, getClearCond) are called there, not inlined.
TrophyGradeMstList *TrophyGradeMstListInstance = NULL;

TrophyGradeMstList *TrophyGradeMstList::shared()
{
    if (!TrophyGradeMstListInstance)
        TrophyGradeMstListInstance = new TrophyGradeMstList();
    return TrophyGradeMstListInstance;
}

TrophyGradeMstList::TrophyGradeMstList()
{
    m_dict = new cocos2d::CCMutableDictionary<std::string, TrophyGradeMst *>();
}

TrophyGradeMstList::~TrophyGradeMstList()
{
}

void TrophyGradeMstList::addObject(TrophyGradeMst *mst)
{
    mst->autorelease();
    m_dict->setObject(mst, mst->getTrophyGradeID());
}

void TrophyGradeMstList::removeAllObjects() { m_dict->removeAllObjects(); }
int TrophyGradeMstList::getCount() { return m_dict->count(); }

cocos2d::CCMutableArray<TrophyGradeMst *> *TrophyGradeMstList::getList()
{
    cocos2d::CCMutableArray<TrophyGradeMst *> *list = new cocos2d::CCMutableArray<TrophyGradeMst *>();
    list->autorelease();

    std::vector<std::string> keys = m_dict->allKeys();
    for (std::vector<std::string>::iterator it = keys.begin(); it != keys.end(); ++it)
        list->addObject(m_dict->objectForKey(*it));

    return list;
}

cocos2d::CCMutableArray<TrophyGradeMst *> *TrophyGradeMstList::getList(std::string trophyID)
{
    cocos2d::CCMutableArray<TrophyGradeMst *> *list = new cocos2d::CCMutableArray<TrophyGradeMst *>();

    cocos2d::CCMutableArray<TrophyGradeMst *> *all = getList();
    for (int i = 0; i < all->count(); i++)
    {
        TrophyGradeMst *mst = all->getObjectAtIndex(i);
        if (mst->getTrophyID() == trophyID)
            list->addObject(mst);
    }

    list->autorelease();
    return list;
}

TrophyGradeMst *TrophyGradeMstList::getObject(std::string trophyGradeID) { return m_dict->objectForKey(trophyGradeID); }

bool TrophyGradeMstList::isAllZero(std::string trophyID)
{
    cocos2d::CCMutableArray<TrophyGradeMst *> *list = getList(trophyID);

    bool allZero = true;
    for (int i = 0; i < list->count(); i++)
    {
        if (list->getObjectAtIndex(i)->getClearCond() != 0)
            allZero = false;
    }
    return allZero;
}
