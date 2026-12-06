#include "StampSetMst.hpp"
#include "CommonUtils.hpp"

// In the game, the list is in its own file: StampSetMst::getStampSetId is called there, not inlined.
StampSetMstList *StampSetMstListInstance = NULL;

StampSetMstList *StampSetMstList::shared()
{
    if (!StampSetMstListInstance)
        StampSetMstListInstance = new StampSetMstList();
    return StampSetMstListInstance;
}

StampSetMstList::StampSetMstList()
{
    m_dict = new cocos2d::CCMutableDictionary<std::string, StampSetMst *>();
}

StampSetMstList::~StampSetMstList()
{
}

void StampSetMstList::addObject(StampSetMst *mst)
{
    mst->autorelease();
    m_dict->setObject(mst, CommonUtils::IntToString(mst->getStampSetId()));
}

void StampSetMstList::removeAllObjects() { m_dict->removeAllObjects(); }
int StampSetMstList::getCount() { return m_dict->count(); }
StampSetMst *StampSetMstList::getObject(std::string key) { return m_dict->objectForKey(key); }
StampSetMst *StampSetMstList::getObjectAtIndex(int index) { return getObjectList()->getObjectAtIndex(index); }

cocos2d::CCMutableArray<StampSetMst *> *StampSetMstList::getObjectList()
{
    cocos2d::CCMutableArray<StampSetMst *> *list = new cocos2d::CCMutableArray<StampSetMst *>();
    list->autorelease();

    std::vector<std::string> keys = m_dict->allKeys();
    for (std::vector<std::string>::iterator it = keys.begin(); it != keys.end(); ++it)
        list->addObject(m_dict->objectForKey(*it));

    return list;
}
