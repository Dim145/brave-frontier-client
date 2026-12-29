#pragma once
// VideoReplayManager: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class VideoReplayManager : public cocos2d::CCNode {
public:
    static VideoReplayManager* shared();
    VideoReplayManager();
    ~VideoReplayManager();
    void startRecording(int);
    bool getIsRecordingSupported();
    void stopRecording();
    void startRecordingForTime(int);
    void pauseRecording();
    void resumeRecording();
    void showRecordView();
    void showWatchView();
    void scheduleRecordTimer(float);
    bool getIsRecording();
    bool getHasRecord();
    void setHasRecord(bool);
    std::string getVideoId();
    void setVideoId(std::string);
    std::string getShareType();
    void onRecordingStopped();
    void setVideoTags(std::string);
    void resetVideoInfo();
    void setIsInitialPopup(bool);
    bool getIsInitialPopup();
    void mainViewDidDisappear();
    void appendShareType(int);
    void videoWillUploadToURL(char const*, char const*);
    void discardLastVideo();
    // members
    short m_15c;
    char _p15e[0x2];
    std::string m_160;
    std::string m_178;
    bool m_190;
};
