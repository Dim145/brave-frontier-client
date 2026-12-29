#pragma once
// FileLoader: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class FileLoader : public cocos2d::CCObject {
public:
    virtual ~FileLoader();
    static FileLoader* shared();
    FileLoader();
    void addLoadFile(std::string, bool);
    void addLoadFile(std::string, std::string);
    void update();
    bool isError();
    void start();
    int count();
    int finishCount();
    void retry();
    std::string getErrorMessage();
    std::string getErrorUrl();
    bool isFinished();
    bool isFinished(int);
    void* getNode(int);
    void isImage(int);
    bool isConnect();
    void clear();
    void setConnectStartFlg(bool);
    int getRetryCnt();
    void threadSleep(int);
    void setInitialDownloadWarningQuit(bool);
    bool getInitialDownloadWarningQuit();
    int countPriority();
    int finishCountPriority();
    void retryPriority();
    bool isErrorPriority();
    int errorCountPriority();
    bool isFinishedPriority();
    bool priorityDownloadExist();
    int specialSamHandler(std::string&);
    void specialCutSceneScriptHandler(std::string&);
    void addLoadFilePriority(std::string, bool, bool);
    void updatePriority(bool);
    void processSamAndCutSceneFile();
    void removeCompletedParsedFile(std::string const&);
    void purgeCompletedPrioriryList();
    bool purgeCompletedPriorityListOnSkip();
    int getSamDLCMarkerCount();
    void specialHandleSamDLCMarkerIPH5();
    int getCutSceneMarkerCount();
    bool getConnectStartFlag();
    void cleanXMLFile();
    void setParsedFileMap();
    void AddFileToParsedMap(std::string const&, std::string const&);
    void handleIPH5Download(std::string const&);
    void getListOfErrorDownloadsPriority();
    void getListOfErrorDownloads();
    bool isExistInList(std::string);
    const std::string& getDLCompleteList();
    bool isFileAlreadyDownloaded(std::string const&);
    // members
    char _p15[0x3];
    bool m_18;
    char _p19[0x7];
    std::string m_20;
    std::string m_38;
    std::string m_50;
    std::string m_68;
    std::string m_80;
    std::string m_98;
    std::string m_b0;
    char _pc8[0x8];
    void* m_d0;
    void* m_d8;
    char _pe0[0x8];
    void* m_e8;
    int m_f0;
    bool m_f4;
    char _pf5[0x3];
    int m_f8;
    short m_fc;
    char _pfe[0x6];
    int m_104;
    bool m_108;
};
