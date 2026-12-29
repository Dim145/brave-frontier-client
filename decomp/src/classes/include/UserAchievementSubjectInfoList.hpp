#pragma once
// UserAchievementSubjectInfoList: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
#include <string>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include "cocos2d.h"
#include "CCMutableArray.h"
#include "CCMutableDictionary.h"
#include <SafeInt.hpp>
class UserAchievementSubjectInfo;
class UserAchievementSubjectInfoList : public cocos2d::CCObject {
public:
    class Data;
    class List;
    class Data {
    public:
        Data(int, int);
        ~Data();
        List* getInfoList();
        const std::string& getInfoList() const;
        const std::string& getFailInfoList();
        const std::string& getFailInfoList() const;
        bool isSame(int, int) const;
        int getAcceptCount() const;
        void setNewFlag(bool);
        bool isNew() const;
        // members
        char _p0[0x8];
        void* m_8;
        void* m_10;
        bool m_18;
    };
    class List {
    public:
        List();
        ~List();
        int getObjectCount() const;
        void addObject(UserAchievementSubjectInfo*);
        void clearObject();
        UserAchievementSubjectInfo* getObject(int);
        UserAchievementSubjectInfo* getObject(int) const;
        void* getObjectAtSubjectID(char const*);
        // members
    };
    static UserAchievementSubjectInfoList* shared();
    UserAchievementSubjectInfoList();
    ~UserAchievementSubjectInfoList();
    void removeAllObjects();
    void addObject(UserAchievementSubjectInfo*, bool);
    UserAchievementSubjectInfoList::Data* getDataObject(int, int);
    void removeDataObject(int, int);
    void update();
    void refreshDataObject();
    void removeDataObject(int);
    // members
    char _p15[0x3];
    void* m_18;
    void* m_20;
    void* m_28;
    void* m_30;
    bool m_38;
};
