#include <string>

#include "cocos2d.h"
#include "jni/JniHelper.h"

class PWWebViewAndroid
{
public:
    void openFacebookPage(const std::string &url);
};

// Flags shared with the Java thread (read under lock by PWWebViewAndroid::update).
static bool s_isLoadingStart = false;
static bool s_isLoadingEnd = false;
static bool s_isClosed = false;

// Scaffolding: stand-ins for the JNI functions that raise these flags and for PWWebViewAndroid::update that reads them:
// without them, the compiler would erase the writes (variables always false, never read).
void PWWebViewAndroid_setFlags(bool start, bool end, bool closed)
{
    s_isLoadingStart = start;
    s_isLoadingEnd = end;
    s_isClosed = closed;
}

bool PWWebViewAndroid_flags()
{
    return s_isLoadingStart || s_isLoadingEnd || s_isClosed;
}

void PWWebViewAndroid::openFacebookPage(const std::string &url)
{
    s_isLoadingStart = false;
    s_isLoadingEnd = false;
    s_isClosed = false;

    cocos2d::JniMethodInfo t;
    if (cocos2d::JniHelper::getStaticMethodInfo(t, "org/cocos2dx/lib/Cocos2dxActivity", "openFacebookPage", "(Ljava/lang/String;)V")) {
        jstring jurl = t.env->NewStringUTF(url.c_str());
        t.env->CallStaticVoidMethod(t.classID, t.methodID, jurl);
        t.env->DeleteLocalRef(jurl);
        t.env->DeleteLocalRef(t.classID);
    }
}
