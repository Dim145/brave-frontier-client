#pragma once
// SuperAnim: generated from the library. Names and offsets are exact, return types and member types are guesses (refine them).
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
class GameLayer;
class SuperAnim {
public:
    class BufferReader;
    class Color;
    class SuperAnimDefMgr;
    class SuperAnimMainDef;
    class SuperAnimMatrix3;
    class SuperAnimNode;
    class SuperAnimNodeListener;
    class SuperAnimObjDrawInfo;
    class SuperAnimSprite;
    class SuperAnimSpriteMgr;
    class SuperAnimTransform;
    class BufferReader {
    public:
        BufferReader();
        ~BufferReader();
        void SetData(unsigned char*, int);
        void* GetDataPtr();
        int GetDataLen() const;
        void Clear();
        int ReadByte() const;
        bool ReadBoolean() const;
        int ReadShort() const;
        long long ReadLong() const;
        std::string ReadString() const;
        // members
    };
    class Color {
    public:
        Color();
        Color(int, int, int, int);
        // void* InterpolateTo(SuperAnim::Color const&, float);
        // members
    };
    class SuperAnimDefMgr {
    public:
        void GetInstance();
        void* Load_GetSuperAnimMainDef(std::string const&, int);
        void UnloadSuperAnimMainDef(std::string const&);
        SuperAnimDefMgr();
        ~SuperAnimDefMgr();
        void DestroyInstance();
        bool LoadSuperAnimMainDef(std::string const&, int);
        // members
        char _p0[0x10];
        void* m_10;
    };
    class SuperAnimMainDef {
    public:
        ~SuperAnimMainDef();
        // members
        char _p0[0x8];
        void* m_8;
        char _p10[0x8];
        void* m_18;
        void* m_20;
        char _p28[0x18];
        std::string m_40;
        char _p58[0x10];
        void* m_68;
        void* m_70;
    };
    class SuperAnimMatrix3 {
    public:
        SuperAnimMatrix3();
        void LoadIdentity();
        // std::string operator*(SuperAnim::SuperAnimMatrix3 const&) const;
        // members
        char _p0[0x8];
        float m_8;
        char _pc[0x8];
        float m_14;
        char _p18[0x8];
        float m_20;
    };
    class SuperAnimNode : public cocos2d::CCNode {
    public:
        virtual void update(float); // 0x20
        virtual float getScaleX(); // 0x50
        virtual void setScaleX(float); // 0x58
        virtual float getScaleY(); // 0x60
        virtual void setScaleY(float); // 0x68
        virtual void draw(); // 0x1f8
        virtual void getDisplayedColor(); // 0x228
        virtual void getDisplayedOpacity(); // 0x230
        virtual bool isCascadeColorEnabled(); // 0x238
        virtual void setCascadeColorEnabled(bool); // 0x240
        virtual void updateDisplayedColor(cocos2d::_ccColor3B const&); // 0x248
        virtual bool isCascadeOpacityEnabled(); // 0x250
        virtual void setCascadeOpacityEnabled(bool); // 0x258
        virtual void updateDisplayedOpacity(unsigned char); // 0x260
        virtual bool getOpacity(); // 0x268
        virtual void setOpacity(unsigned char); // 0x270
        virtual void* getColor(); // 0x278
        virtual void setColor(cocos2d::_ccColor3B const&); // 0x280
        virtual bool isOpacityModifyRGB(); // 0x288
        virtual void setOpacityModifyRGB(bool); // 0x290
        virtual void _v83(); // 0x298
        virtual void _v84(); // 0x2a0
        virtual void _v85(); // 0x2a8
        virtual void _v86(); // 0x2b0
        virtual void _v87(); // 0x2b8
        virtual void _v88(); // 0x2c0
        virtual void _v89(); // 0x2c8
        virtual void _v90(); // 0x2d0
        SuperAnimNode();
        ~SuperAnimNode();
        // void* create(std::string, int, SuperAnim::SuperAnimNodeListener*);
        // int Init(std::string, int, SuperAnim::SuperAnimNodeListener*, int);
        void updateSuper();
        int HasSection(std::string const&);
        int PlaySection(std::string const&, bool);
        void Pause();
        void Resume();
        bool IsPause();
        bool IsPlaying();
        int GetCurFrame();
        std::string GetCurSectionName();
        GameLayer* setBlendAdd();
        const std::string& animSpd(float);
        bool IsLoop();
        bool IsFlipX();
        bool IsFlipY();
        int GetId();
        void setLoop(bool);
        int ReplaySection();
        void setFlipX(bool);
        void setFlipY(bool);
        void setSpeedFactor(float);
        void setScale(float);
        void setWhiteTexture(bool);
        bool is_mAnimHandlerValid();
        int getFirstFrameNumOfCurLabel();
        int getLastFrameNumOfCurLabel();
        // members
        char _p15c[0x4];
        void* m_160;
        bool m_168;
        bool m_169;
        bool m_16a;
        char _p16b[0x1];
        float m_16c;
        bool m_170;
        bool m_171;
        short m_172;
        bool m_174;
        bool m_175;
        bool m_176;
        bool m_177;
        std::string m_178;
        int m_190;
        char _p194[0x4];
        void* m_198;
        std::string m_1a0;
        void* m_1b8;
        void* m_1c0;
        std::string m_1c8;
        float m_1e0;
        float m_1e4;
        float m_1e8;
        float m_1ec;
        bool m_1f0;
        char _p1f1[0x7];
        int m_1f8;
        bool m_1fc;
        char _p1fd[0x3];
        float m_200;
    };
    class SuperAnimNodeListener {
    public:
        void OnAnimSectionEnd(int, std::string);
        // members
    };
    class SuperAnimObjDrawInfo {
    public:
        ~SuperAnimObjDrawInfo();
        // members
        char _p0[0x10];
        void* m_10;
    };
    class SuperAnimSprite {
    public:
        SuperAnimSprite();
        SuperAnimSprite(cocos2d::CCTexture2D*);
        void SetTexture(cocos2d::CCTexture2D*);
        SuperAnimSprite(cocos2d::CCTexture2D*, cocos2d::CCRect, cocos2d::CCPoint);
        void SetTexture(cocos2d::CCTexture2D*, cocos2d::CCRect, cocos2d::CCPoint);
        ~SuperAnimSprite();
        void Draw();
        // members
        char _p0[0x10];
        void* m_10;
        char _p18[0x10];
        void* m_28;
        char _p30[0x10];
        void* m_40;
        char _p48[0x10];
        void* m_58;
    };
    class SuperAnimSpriteMgr {
    public:
        void* GetInstance();
        std::string LoadSuperAnimSprite(std::string);
        void UnloadSuperSprite(std::string);
        SuperAnimSpriteMgr();
        ~SuperAnimSpriteMgr();
        void DestroyInstance();
        void* GetSpriteById(std::string);
        // members
        char _p0[0x8];
        void* m_8;
        void* m_10;
    };
    class SuperAnimTransform {
    public:
        SuperAnimTransform();
        void Scale(float, float);
        // std::string TransformSrc(SuperAnim::SuperAnimTransform const&);
        // std::string InterpolateTo(SuperAnim::SuperAnimTransform const&, float);
        // members
        char _p0[0x8];
        float m_8;
        char _pc[0x4];
        float m_10;
        float m_14;
        char _p18[0x8];
        int m_20;
    };
    enum SuperAnimHandler { SuperAnimHandler_0 };
    enum SuperAnimLabel { SuperAnimLabel_0 };
    void ReloadSuperAnimShader();
    std::string LoadSuperAnimSprite(std::string);
    void UnloadSuperSprite(std::string);
    std::string GetSuperAnimHandler(std::string const&, int);
    void BeginIterateAnimObjDrawInfo();
    bool IterateAnimObjDrawInfo(SuperAnim::SuperAnimHandler const&, SuperAnim::SuperAnimObjDrawInfo&);
    void IncAnimFrameNum(SuperAnim::SuperAnimHandler&, float, bool&);
    int HasSection(SuperAnim::SuperAnimHandler const&, std::string);
    int PlayBySection(SuperAnim::SuperAnimHandler&, std::string);
    void AnimSpdSet(SuperAnim::SuperAnimHandler&, float);
    bool LoadAnimFile(std::string const&, int);
    void UnloadAnimFile(std::string const&);
    bool SuperAnimLabelLess(SuperAnim::SuperAnimLabel const&, SuperAnim::SuperAnimLabel const&);
    std::string getSamSupportingFiles(std::string);
    // members
    char _p0[0x8];
    int m_8;
    char _pc[0x4];
    void* m_10;
    int m_18;
    char _p1c[0x1c];
    void* m_38;
    float m_40;
    char _p44[0xc];
    bool m_50;
    char _p51[0x3];
    float m_54;
};
