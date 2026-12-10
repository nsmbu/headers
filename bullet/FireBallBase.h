#pragma once

#include <actor/ActorState.h>
#include <actor/ChibiEatCallback.h>
#include <actor/EatCallback.h>
#include <audio/GameAudio.h>
#include <collision/BgCollision.h>
#include <collision/DrcTouchCallBack.h>
#include <effect/LevelEffect.h>
#include <graphics/LevelDynamicLight.h>
#include <map_obj/MaskDraw.h>
#include <state/MStateVirtualID.h>

// vtbl Address: 0x1003B354
class EatCallbackFireBall : public EatCallback
{
public:
    // Address: 0x0216FB00
    EatCallbackFireBall(UniqueID owner_id);

    // Address: 0x0216FB68
    bool setEatTongue(Actor* yoshi) override;
    // Address: 0x0216FCE4
    void setEatTongueOff(Actor* yoshi) override;
};
static_assert(sizeof(EatCallbackFireBall) == sizeof(EatCallback), "EatCallbackFireBall size mismatch");

// vtbl Address: 0x1003B3B4
class ChibiEatCallbackFireBall : public ChibiEatCallback
{
public:
    // Address: 0x0216FD98
    ChibiEatCallbackFireBall(UniqueID owner_id);

    // Address: 0x0216FE00
    Actor* setEatIn(Actor* chibi_yoshi) override;
};
static_assert(sizeof(ChibiEatCallback) == sizeof(ChibiEatCallback), "ChibiEatCallbackFireBall size mismatch");

// vtbl Address: 0x1003B09C
class FireBallDrcTouchCallBack : public DrcTouchCallBack
{
public:
    // Address: 0x0216F9F0
    bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
    // Address: 0x02171600
    void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos) override;
};
static_assert(sizeof(FireBallDrcTouchCallBack) == sizeof(DrcTouchCallBack), "FireBallDrcTouchCallBack size mismatch");

// vtbl Address: 0x1003B0F4
class FireBallBase : public ActorState
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9EF8
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA0AC
    SEAD_RTTI_OVERRIDE(FireBallBase, ActorState)

protected:
    // Address: 0x1003B078
    static const BgCollisionData cFireBallFoot;
    // Address: 0x1003B084
    static const BgCollisionData cFireBallHead;
    // Address: 0x1003B090
    static const BgCollisionData cFireBallWall;

    /**
     * @brief -4.0f
     * @par Address: 0x1003B070
     */
    static const f32 cMaxFallSpeed;
    /**
     * @brief -0.4375f
     * @par Address: 0x1003B074
     */
    static const f32 cGravity;

public:
    // Address: 0x0216FED0
    FireBallBase(const ActorCreateParameter& param);
    ~FireBallBase() override { }

    // Address: 0x0217001C
    Result create() override;
    // Address: 0x021701E0
    bool preExecute() override;
    // Address: 0x021703D0
    bool execute() override;
    // Address: 0x021706EC
    bool draw() override;
    // Address: 0x02170714
    Result destroy() override;

    // Address: 0x02170750
    virtual void removeCc() override;
    // Address: 0x021707b0
    virtual void reviveCc() override;

    // StateID_Move         Address: 0x101F8044
    // initializeState_Move Address: 0x02171740
    // executeState_Move    Address: 0x02171744
    // finalizeState_Move   Address: 0x02171748
    DECLARE_STATE_VIRTUAL_ID_BASE(FireBallBase, Move)
    // StateID_Kill         Address: 0x101F8068
    // initializeState_Kill Address: 0x02170820
    // executeState_Kill    Address: 0x021708A4
    // finalizeState_Kill   Address: 0x0217174C
    DECLARE_STATE_VIRTUAL_ID_BASE(FireBallBase, Kill)
    // StateID_EatIn            Address: 0x101F808C
    // initializeState_EatIn    Address: 0x02171750
    // executeState_EatIn       Address: 0x021708C0
    // finalizeState_EatIn      Address: 0x02171754
    DECLARE_STATE_VIRTUAL_ID_BASE(FireBallBase, EatIn)
    // StateID_EatNow            Address: 0x101F80B0
    // initializeState_EatNow    Address: 0x02171758
    // executeState_EatNow       Address: 0x0217175C
    // finalizeState_EatNow      Address: 0x02171760
    DECLARE_STATE_VIRTUAL_ID_BASE(FireBallBase, EatNow)

    // Address: 0x02171764
    virtual void killSE()
    {
        GameAudio::getAudioObjMap()->startSound("SE_OBJ_EMY_FIRE_DISAPP", mPos);
    }

    // Address: 0x021717C4
    virtual void hitDrcTouch()
    {
        killSE();
        killNoSE();
        GameAudio::getAudioObjMap()->startSound("SE_EMY_CMN_TOUCH_DISAPPEAR", mPos, 
            nw::snd::OutputLine::OUTPUT_LINE_DRC|nw::snd::OutputLine::OUTPUT_LINE_MAIN);
    }

    // Address: 0x02171840
    virtual bool initialize()
    {
        return true;
    }

    // Address: 0x02171848
    virtual bool createCheck()
    {
        return true;
    }

    // Address: 0x02171850
    virtual void setCc()
    {
    }

    // Address: 0x02170B08
    virtual void setBc();

    // Address: 0x02171854
    virtual void chgZpos()
    {
    }

    // Address: 0x02170B2C
    virtual void fireEffect();

    // Address: 0x02170C08
    virtual void beginSplash(f32);

    // Address: 0x02170D00
    virtual void beginAirSplash(const BgCollision::AirWaterFaceInfo& face_info);

    // Address: 0x02170DF8
    virtual void beginWaveYoganSplash(f32);

    // Address: 0x02170EA4
    virtual void beginPoisonSplash(f32);

    // Address: 0x02171858
    virtual f32 getLightRad() const
    {
        return 120.0f;
    }

    // Address: 0x02171864
    virtual u32 getFadeOutTime() const
    {
        return 24;
    }

    // Address: 0x0217186C
    virtual void decFireBallCount_()
    {
    }

    // Address: 0x02170F9C
    virtual void beginYoganSplash(f32);

    // Address: 0x0216FC4C
    void killNoSE();

    // Address: 0x021702B4
    bool lightProc();

    // Address: 0x021703C8
    bool cullCheck();

    // Address: 0x021708DC
    bool checkHitBlackPakkun_();

    // Address: 0x02170980
    void checkBoneCoaster_();

protected:
    CircleLightMask             mLightMask;
    f32                         mLightRadius;
    EatCallbackFireBall         mEatCallback;
    ChibiEatCallbackFireBall    mChibiEatCallback;
    sead::Vector3f              _183c;
    sead::Vector3f              _1848;
    bool                        mIsKill;
    u32                         mKillTimer;
    Angle3                      mEffectAngle;
    LevelEffect                   mEffect;
    LevelDynamicLight                       mLight;
    Collision         mCollisionCheckDrcTouch;
    FireBallDrcTouchCallBack    mDrcTouchCallback;
    BgCollision::AirWaterFaceInfo   mAirWaterFaceInfo;
    u8                          _1a54[4];
};
static_assert(sizeof(FireBallBase) == 0x1A58, "FireBallBase size mismatch");
