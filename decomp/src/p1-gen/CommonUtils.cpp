#include <string>

#include "cocos2d.h"
#include "jni/JniHelper.h"

#define JNI_PACKAGE "sg/gumi/bravefrontier/"

class CommonUtils
{
public:
    static void sendAppDriverActionResult(const std::string &result);
};

void CommonUtils::sendAppDriverActionResult(const std::string &result)
{
    cocos2d::JniMethodInfo t;
    if (cocos2d::JniHelper::getStaticMethodInfo(t, (std::string(JNI_PACKAGE) + "BraveFrontierJNI").c_str(), "sendAdSdkActionResult", "(Ljava/lang/String;)V")) {
        jstring jresult = t.env->NewStringUTF(result.c_str());
        t.env->CallStaticVoidMethod(t.classID, t.methodID, jresult);
        t.env->DeleteLocalRef(jresult);
        t.env->DeleteLocalRef(t.classID);
    }
}
