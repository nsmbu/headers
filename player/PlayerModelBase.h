#pragma once

#include <graphics/FrameControl.h>
#include <graphics/Renderer.h>
#include <graphics/RenderObjScene.h>
#include <player/PlayerAnm.h>
#include <utility/Angle.h>

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

class AnimModelBase;
typedef AnimModelBase AnimModel;
class ModelRes;

// TODO: verify this vtable

enum PlayerModelType
{
    cPlayerModelType_Mario = 0,
    cPlayerModelType_Luigi,
    cPlayerModelType_NumMario,

    cPlayerModelType_BlueToad = cPlayerModelType_NumMario,
    cPlayerModelType_YellowToad,
    cPlayerModelType_NpcToad,      // i.e., Red Toad

    cPlayerModelType_Nabbit,
    cPlayerModelType_Yoshi,
    cPlayerModelType_Mii,
    cPlayerModelType_Num
};
static_assert(cPlayerModelType_Num == 8);
static_assert(sizeof(PlayerModelType) == 0x4, "PlayerModelType size mismatch");

enum DarkType
{
    cDarkType_InvTevColor0 = 0,   ///< Set for normal & tower door
    cDarkType_TevKColor3          ///< Set for castle door
};
static_assert(sizeof(DarkType) == 0x4, "DarkType size mismatch");

enum HeadType
{
    cHeadType_Normal = 0,
    cHeadType_BonusCap
};
static_assert(sizeof(HeadType) == 0x4, "HeadType size mismatch");

/*
PlayerModelBase::setForceReleaseBodyAnm()
PlayerModelBase::getExtraMdlRes_() const
PlayerModelBase::getExtraMdlResPtr_()
PlayerModelBase::getExtraAnmRes_() const
PlayerModelBase::getExtraAnmResPtr_()
PlayerModelBase::getPlayerModelGenerateType_()

PlayerModelBase::getBodyFrame(unsigned int) const

PlayerModelBase::getJointMtxIndexImpl_(sead::Matrix34<float>*, int) const
PlayerModelBase::getJointPosIndexImpl_(sead::Vector3<float>*, int) const

PlayerModelBase::setForceReleaseBodyAnm()
*/

// vtbl Address: 0x1016BCE4
class PlayerModelBase : public sead::IDisposer
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9D24
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EBA78
    SEAD_RTTI_BASE(PlayerModelBase)

public:
    enum Flag
    {
        cFlag_IsCarry                   = 1 <<  0,
        cFlag_IsLiftUp                  = 1 <<  1,
        cFlag_IsCarryBalloonChibiYoshi  = 1 <<  2,
        cFlag_IsCarryBubbleChibiYoshi   = 1 <<  3,
        cFlag_Bit4                      = 1 <<  4,
        cFlag_Bit5                      = 1 <<  5,
        cFlag_Bit6                      = 1 <<  6,
        // ...
        cFlag_Bit9                      = 1 <<  9,
        cFlag_IsStarAnm                 = 1 << 10,
        cFlag_IsOnHDokan                = 1 << 11,
        cFlag_IsWaitL                   = 1 << 12,
        cFlag_IsWaitR                   = 1 << 13,
        cFlag_IsRideCloudWait           = 1 << 14,
        cFlag_IsRideLiftWait            = 1 << 15,

        cFlag_None                      = 0
    };

    enum AnmFlagBit
    {
        cAnmFlagBit_Sit                 =  0,
        cAnmFlagBit_Carry,
        cAnmFlagBit_Hang,
        cAnmFlagBit_HangCliff,
        cAnmFlagBit_Swim,
        cAnmFlagBit_5,
        cAnmFlagBit_6,
        cAnmFlagBit_7,
        cAnmFlagBit_8,
        cAnmFlagBit_9,
        cAnmFlagBit_Jump,
        // ...
        cAnmFlagBit_Slope               = 12,
        // ...
        cAnmFlagBit_Dir_L               = 14,
        cAnmFlagBit_Dir_R,
        cAnmFlagBit_16,
        // ...
        cAnmFlagBit_Personal_Luigi      = 20,
        cAnmFlagBit_Personal_Kinopio,
        cAnmFlagBit_Personal_Musa,
        cAnmFlagBit_Personal_Penguin,
        cAnmFlagBit_Personal_Propeller
    };
    static_assert(sizeof(AnmFlagBit) == 4);

    enum AnmFlagType
    {
        cAnmFlagType_Main = 0,
        cAnmFlagType_Body,
        cAnmFlagType_Unknown,
        cAnmFlagType_Num
    };
    static_assert(cAnmFlagType_Num == 3);

    enum FaceAngleOverrideFlag
    {
        cFaceAngleOverrideFlag_X = 1 << 0,  // Never used
        cFaceAngleOverrideFlag_Y = 1 << 1,
        cFaceAngleOverrideFlag_Z = 1 << 2
    };

    enum RandomType
    {
        cRandomType_Uniform = 0,
        cRandomType_RightSkew
    };
    static_assert(sizeof(RandomType) == 0x4, "PlayerModelBase::RandomType size mismatch");

    enum AnmBindModel
    {
        cAnmBindModel_Main = 0,
        cAnmBindModel_Body,
        cAnmBindModel_Tail,

        cAnmBindModel_Num
    };
    static_assert(sizeof(AnmBindModel) == 0x4, "PlayerModelBase::AnmBindModel size mismtach");

public:
    // Address: 0x02920CA8
    PlayerModelBase(const sead::SafeString& model_res_key, const sead::SafeString& anm_res_key);
    // Address: 0x02920E8C
    ~PlayerModelBase() override;

    virtual void setFaceExpression_(PlayerAnm::FaceExpression type) = 0;
    virtual bool setPersonalAnm_(ModelRes** anm_res, sead::BufferedSafeString* anm_name, PlayerAnmLabel::AnmType anm_id, bool body) = 0;
    virtual bool setPersonalRideAnm_(ModelRes** anm_res, sead::BufferedSafeString* anm_name, PlayerAnmLabel::AnmType anm_id) = 0;
    virtual void setFootAnm_(ModelRes* anm_res, const sead::BufferedSafeString& anm_name, FrameControl::PlayMode mode, f32 rate, f32 frame, f32 blend_duration) = 0;
    virtual void setBodyAnm_(ModelRes* anm_res, const sead::BufferedSafeString& anm_name, FrameControl::PlayMode mode, f32 rate, f32 frame, f32 blend_duration) = 0;
    virtual void setAnmBindBone_() = 0;
    virtual void calcCore_() = 0;
    virtual void calcFinalImpl_() = 0;
    virtual void setDrawPriority(DrawPriorityOpa prio_opa, DrawPriorityXlu prio_xlu) = 0;
    virtual void setDrawFlag(u32 flag) = 0;
    virtual void setDoorDark(DarkType type, f32 value) = 0;
    // Address: 0x02920F9C
    virtual f32 getDefaultRate_(PlayerAnmLabel::AnmType anm_id);
    // Address: 0x02920FB0
    virtual f32 getDefaultBlendFrame_(PlayerAnmLabel::AnmType anm_id);
    // Address: 0x02921524
    virtual void setAnm(PlayerAnmLabel::AnmType anm_id, f32 rate, f32 blend_duration = 0.0f, f32 frame = 0.0f);
    virtual void releaseBodyAnm(f32 blend_duration) = 0;
    virtual void setCarryBodyAnm(bool bubble_reset_frame, f32 blend_duration) = 0;
    // Address: 0x02921E50
    virtual bool setJumpAnmVariation_(sead::BufferedSafeString* anm_name, PlayerAnmLabel::AnmType anm_id, bool body);
    // Address: 0x029220E8
    virtual void setBodyRate(f32 rate);
    // Address: 0x0292212C
    virtual void setBodyFrame(f32 frame);
    // Address: 0x02922210
    virtual void getJointMtx(sead::Matrix34f* mtx, const sead::SafeString& name) const;
    virtual void playAnimation() = 0;
    // Address: 0x029224F8
    virtual void draw();
    // Address: 0x029229D8
    virtual void startStarAnm()
    {
        mFlag.set(cFlag_IsStarAnm);
    }
    // Address: 0x029229E8
    virtual void endStarAnm()
    {
        mFlag.reset(cFlag_IsStarAnm);
    }
    virtual f32 getModelScale() = 0;

    // Address: 0x02920EE0
    void calcStoopOffset_();
    // Address: 0x02920F88
    void resetAnmType();

    // Address: 0x02921280
    void setBodyAnm(PlayerAnmLabel::AnmType anm_id, f32 rate, f32 frame = 0.0f, f32 blend_duration = 0.0f);
    // Address: 0x029219F8
    void copyLinkAnm(f32 blend_duration);

    // Address: 0x02921444
    void setLinkAnm_(PlayerAnmLabel::AnmType anm_id, f32 rate, f32 blend_duration = 0.0f, f32 frame = 0.0f);
    // Address: 0x02921A40
    void setRideAnm_(PlayerAnmLabel::AnmType anm_id, f32 rate, f32 blend_duration = 0.0f, f32 frame = 0.0f);
    // Address: 0x029214F0
    void setSlopeBodyAnm_(f32 blend_duration);

    // Address: 0x02921DB4
    void setJumpAnmRand(RandomType rnd_type);

    // Address: 0x02921088
    void setRate(f32 rate);
    // Address: 0x029219F0
    f32 getRate() const;

    // Address: 0x02921058
    void setFootRate(f32 rate);
    // Address: 0x029220E0
    f32 getFootRate() const;

    // Address: 0x029214E0
    f32 getBodyRate() const;

    // Address: 0x02920FC4
    void setRateImpl_(AnmBindModel skl_anim, f32 rate);
    // Address: 0x029214B8
    f32 getRateImpl_(AnmBindModel skl_anim) const;

    // Address: 0x0292211C
    bool isStop() const;
    // Address: 0x02922124
    bool isBodyStop() const;
    // Address: 0x029220F0
    bool isStopImpl_(AnmBindModel skl_anim) const;

    // Address: 0x02921178
    void setFrame(f32 frame);
    // Address: 0x02921210
    f32 getFrame() const;

    // Address: 0x02921170
    void setFootFrame(f32 frame);
    f32 getFootFrame() const { return getFrame(); }

    // Address: 0x029214E8
    f32 getBodyFrame() const;

    // Address: 0x029210F8
    void setFrameImpl_(AnmBindModel skl_anim, f32 frame);
    // Address: 0x029211E8
    f32 getFrameImpl_(AnmBindModel skl_anim) const;

    // Address: 0x02922158
    bool checkFrame(f32 frame) const;
    // Address: 0x02922160
    bool checkBodyFrame(f32 frame) const;
    // Address: 0x02922134
    bool checkFrameImpl_(AnmBindModel skl_anim, f32 frame) const;

    // Address: 0x02922194
    bool isLoopNow() const;
    // Address: Deleted
    bool isBodyLoopNow() const;
    // Address: 0x02922168
    bool isLoopNowImpl_(AnmBindModel skl_anim) const;

    // Address: 0x0292219C
    f32 getMaxFrame() const;

    // Address: 0x02921060
    bool isBodyAnmPlay() const;

    // Address: 0x029221B0
    void getJointMtxByIndex(sead::Matrix34f* mtx, s32 index) const;
    // Address: 0x029221D4
    void getJointPosByIndex(sead::Vector3f* pos, s32 index) const;

    // Address: 0x029222BC
    void getJointPos(sead::Vector3f* pos, const sead::SafeString& name) const;

    // Address: 0x02922304
    void calc(const sead::Matrix34f& mtx);
    // Address: 0x029224E8
    void calcFinal();

    // Address: 0x02922578
    void cancelCarry();

    // Address: 0x029225AC
    void onCarryEnemy();
    // Address: 0x029225D0
    void onCarryPlayer();
    // Address: 0x029225F4
    void onCarryBalloonChibiYoshi();

    void onCarryBubbleChibiYoshi()
    {
        mFlag.set(cFlag_IsCarryBubbleChibiYoshi);
    }

    // Address: 0x0292250C
    void offCarryEnemy();
    // Address: 0x02922530
    void offCarryPlayer();
    // Address: 0x02922554
    void offCarryBalloonChibiYoshi();

    void offCarryBubbleChibiYoshi()
    {
        mFlag.reset(cFlag_IsCarryBubbleChibiYoshi);
    }

    // Address: 0x0292123C
    bool isCarry() const;
    // Address: 0x02921218
    bool isCarryLiftUp() const;

    bool isCarryBalloonChibiYoshi() const
    {
        return mFlag.isOn(cFlag_IsCarryBalloonChibiYoshi);
    }

    bool isCarryBubbleChibiYoshi() const
    {
        return mFlag.isOn(cFlag_IsCarryBubbleChibiYoshi);
    }

    bool isStarAnm() const
    {
        return mFlag.isOn(cFlag_IsStarAnm);
    }

    // Address: 0x02922618
    bool isFootStepTiming();

    /**
     * @note Cafe only.
     * @par Address: 0x029227D0
     */
    bool isCourseSelectScene();

    // Address: 0x02921D48
    u32 getRandom_(u32 max);

    s32 getAnmID() const
    {
        return mAnm;
    }

    ModelRes* getModelResFile() const
    {
        return mModelRes;
    }

    ModelRes* getAnmResFile() const
    {
        return mAnmRes;
    }

    const sead::Matrix34f& getMtxSr() const
    {
        return mMtxSr;
    }

    sead::Vector3f* getHeadTopPosP()
    {
        return &mHeadTopPos;
    }

    sead::Vector3f* getHeadPosP()
    {
        return &mHeadPos;
    }

    Renderer::SceneType getSceneType() const
    {
        return mSceneType;
    }

    bool isValidSceneType() const
    {
        return 0 <= mSceneType && mSceneType < Renderer::cSceneType_Num;
    }

    u32 getAnmFlag(AnmFlagType type) const
    {
        return mAnmFlag[type];
    }

    u32 getAnmFlag() const
    {
        return mAnmFlag[cAnmFlagType_Main];
    }

    u32 getBodyAnmFlag() const
    {
        return mAnmFlag[cAnmFlagType_Body];
    }

    bool isAnmFlag(AnmFlagType type, u32 flag) const
    {
        return mAnmFlag[type] & flag;
    }

    bool isAnmFlagBit(AnmFlagType type, AnmFlagBit bit) const
    {
        return isAnmFlag(type, 1 << bit);
    }

    bool isAnmFlag(u32 flag) const
    {
        return isAnmFlag(cAnmFlagType_Main, flag);
    }

    bool isAnmFlagBit(AnmFlagBit bit) const
    {
        return isAnmFlagBit(cAnmFlagType_Main, bit);
    }

    bool isSitAnm() const
    {
        return isAnmFlagBit(cAnmFlagBit_Sit);
    }

    bool isCarryAnm() const
    {
        return isAnmFlagBit(cAnmFlagBit_Carry);
    }

    bool isHangAnm() const
    {
        return isAnmFlagBit(cAnmFlagBit_Hang);
    }

    bool isHangCliffAnm() const
    {
        return isAnmFlagBit(cAnmFlagBit_HangCliff);
    }

    bool isSwimAnm() const
    {
        return isAnmFlagBit(cAnmFlagBit_Swim);
    }

    bool isJumpAnm() const
    {
        return isAnmFlagBit(cAnmFlagBit_Jump);
    }

    bool isDirAnm() const
    {
        return isAnmFlag(1 << cAnmFlagBit_Dir_L | 1 << cAnmFlagBit_Dir_R);
    }

    bool isDirAnmL() const
    {
        return isAnmFlagBit(cAnmFlagBit_Dir_L);
    }

    bool isDirAnmR() const
    {
        return isAnmFlagBit(cAnmFlagBit_Dir_R);
    }

    bool isLuigiPersonalAnm() const
    {
        return isAnmFlagBit(cAnmFlagBit_Personal_Luigi);
    }

    bool isMusaPersonalAnm() const
    {
        return isAnmFlagBit(cAnmFlagBit_Personal_Musa);
    }

    bool isPenguinPersonalAnm() const
    {
        return isAnmFlagBit(cAnmFlagBit_Personal_Penguin);
    }

    bool isPropellerPersonalAnm() const
    {
        return isAnmFlagBit(cAnmFlagBit_Personal_Propeller);
    }

    bool isBodyAnmFlag(u32 flag) const
    {
        return isAnmFlag(cAnmFlagType_Body, flag);
    }

    bool isBodyAnmFlagBit(AnmFlagBit bit) const
    {
        return isAnmFlagBit(cAnmFlagType_Body, bit);
    }

    bool isCarryBodyAnm() const
    {
        return isBodyAnmFlagBit(cAnmFlagBit_Carry);
    }

    bool isJumpBodyAnm() const
    {
        return isBodyAnmFlagBit(cAnmFlagBit_Jump);
    }

    bool isSlopeBodyAnm() const
    {
        return isBodyAnmFlagBit(cAnmFlagBit_Slope);
    }

    bool isPenguinPersonalBodyAnm() const
    {
        return isBodyAnmFlagBit(cAnmFlagBit_Personal_Penguin);
    }

    void changeFaceAngleOverrideFlag(FaceAngleOverrideFlag flag, bool enable)
    {
        mFaceAngleOverrideFlag.change(flag, enable);
    }

    const Angle3& getFaceAngleOverride() const
    {
        return mFaceAngleOverride;
    }

    void setFaceAngleOverride(const Angle3& angle)
    {
        mFaceAngleOverride = angle;
    }

    void resetFaceAngleOverride()
    {
        mFaceAngleOverride.x = 0;
        mFaceAngleOverride.y = 0;
        mFaceAngleOverride.z = 0;
    }

    void resetFaceAngleOverrideFlag()
    {
        mFaceAngleOverrideFlag.makeAllZero();
    }

    void onOnHDokan()
    {
        mFlag.set(cFlag_IsOnHDokan);
    }

    void offOnHDokan()
    {
        mFlag.reset(cFlag_IsOnHDokan);
    }

    bool isOnHDokan() const
    {
        return mFlag.isOn(cFlag_IsOnHDokan);
    }

    void onWaitL()
    {
        mFlag.set(cFlag_IsWaitL);
    }

    void onWaitR()
    {
        mFlag.set(cFlag_IsWaitR);
    }

    void offWait()
    {
        mFlag.reset(cFlag_IsWaitL);
        mFlag.reset(cFlag_IsWaitR);
    }

    bool isWaitL() const
    {
        return mFlag.isOn(cFlag_IsWaitL);
    }

    bool isWaitR() const
    {
        return mFlag.isOn(cFlag_IsWaitR);
    }

    void onRideCloudWait()
    {
        mFlag.set(cFlag_IsRideCloudWait);
    }

    void offRideCloudWait()
    {
        mFlag.reset(cFlag_IsRideCloudWait);
    }

    bool isRideCloudWait() const
    {
        return mFlag.isOn(cFlag_IsRideCloudWait);
    }

    void onRideLiftWait()
    {
        mFlag.set(cFlag_IsRideLiftWait);
    }

    void offRideLiftWait()
    {
        mFlag.reset(cFlag_IsRideLiftWait);
    }

    bool isRideLiftWait() const
    {
        return mFlag.isOn(cFlag_IsRideLiftWait);
    }

protected:
    ModelRes*               mModelRes;
    ModelRes*               mAnmRes;
    AnimModel*              mModel;
    s32                     mAnm;
    s32                     mBodyAnm;
    s32                     mRideAnm;
    PlayerModelBase*        mLinkPlayer;
    sead::Matrix34f         mMtxSrt;
    sead::Matrix34f         mMtxSr;
    sead::Vector3f          mHeadTopPos;
    sead::Vector3f          mHeadPos;
    PlayerModelType         mType;
    Renderer::SceneType     mSceneType;
    PlayerAnm::FaceExpression mFaceExpression;
    s32                     mDefaultExpressionTimer;
    f32                     mOffsetY;
    f32                     mStoopOffsetCurrent;
    f32                     mStoopOffsetTarget;
    f32                     mStoopOffsetBlendFramesRemaining;
    sead::SafeArray<
        u32,
        cAnmFlagType_Num
    >                       mAnmFlag;
    sead::BitFlag32         mFlag;
    s32                     mJumpIndex;
    s32                     mJumpIndexPrev;         // Maybe?
    Angle3                  mFaceAngleOverride;     // X is always set to 0 and never actually used
    sead::BitFlag32         mFaceAngleOverrideFlag;
    bool                    mCarryStateChanged;

    static const s32 cJumpMax = 3;

    // Address: 0x1022AC80
    static const sead::SafeString cJumpAnmVarDt[];
    // Address: 0x1022AC98
    static const sead::SafeString c2JumpAnmVarDt[];
    // Address: 0x1022ACB0
    static const sead::SafeString c2JumpedAnmVarDt[];
};
static_assert(sizeof(PlayerModelBase) == 0xF0, "PlayerModelBase size mismatch");
