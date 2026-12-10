#pragma once

#include <actor/ActorState.h>
#include <actor/EatCallback.h>
#include <actor/ChibiEatCallback.h>
#include <audio/GameAudio.h>
#include <collision/DrcTouchCallBack.h>
#include <effect/LevelEffect.h>
#include <graphics/LevelDynamicLight.h>
#include <map_obj/MaskDraw.h>
#include <state/MStateVirtualID.h>

// vtbl Address: 0x1003E9C0
class IceBallDrcTouchCallBack : public DrcTouchCallBack
{
public:
    // Address: 0x0217F5D4
    bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
    // Address: 0x02171600
    void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos) override;
};
static_assert(sizeof(IceBallDrcTouchCallBack) == sizeof(DrcTouchCallBack), "IceBallDrcTouchCallBack size mismatch");

// vtbl Address: 0x1003EC30
class EatCallbackIceBall : public EatCallback
{
public:
    // Address: 0x0217F6E4
    EatCallbackIceBall(UniqueID owner_id);

    // Address: 0x0217F74C
    void eatMove(Actor* yoshi) override;
    // Address: 0x0217F800
    bool setEatTongue(Actor* yoshi) override;
};
static_assert(sizeof(EatCallbackIceBall) == sizeof(EatCallback), "EatCallbackIceBall size mismatch");

// vtbl Address: 0x1003EC90
class ChibiEatCallbackIceBall : public ChibiEatCallback
{
public:
    // Address: 0x0217F930
    ChibiEatCallbackIceBall(UniqueID owner_id);

    // Address: 0x0217F998
    Actor* setEatIn(Actor* chibi_yoshi) override;
};
static_assert(sizeof(ChibiEatCallbackIceBall) == sizeof(ChibiEatCallback), "ChibiEatCallbackIceBall size mismatch");

// vtbl Address: 0x1003EA18
class IceBallBase : public ActorState
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9fAC
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA0B0
    SEAD_RTTI_OVERRIDE(IceBallBase, ActorState)

public:
    // Address: 0x0217FA5C
    IceBallBase(const ActorCreateParameter& param);
    ~IceBallBase() override { }

    // Address: 0x0217FB8C
    Result create() override;
    // Address: 0x0217FD34
    bool execute() override;
    // Address: 0x02180028
    bool draw() override;
    // Address: 0x02180C04
    Result destroy() override;

    // Address: 0x02180050
    virtual void removeCc() override;
    // Address: 0x021800B0
    virtual void reviveCc() override;

    // StateID_Move         Address: 0x101F85B4
    // initializeState_Move Address: 0x02180120
    // executeState_Move    Address: 0x02180130
    // finalizeState_Move   Address: 0x02180C0C
    DECLARE_STATE_VIRTUAL_ID_BASE(IceBallBase, Move)
    // StateID_Kill         Address: 0x101F85D8
    // initializeState_Kill Address: 0x02180234
    // executeState_Kill    Address: 0x021802B8
    // finalizeState_Kill   Address: 0x02180C10
    DECLARE_STATE_VIRTUAL_ID_BASE(IceBallBase, Kill)
    // StateID_EatIn            Address: 0x101F85FC
    // initializeState_EatIn    Address: 0x02180C14
    // executeState_EatIn       Address: 0x021802D4
    // finalizeState_EatIn      Address: 0x02180C18
    DECLARE_STATE_VIRTUAL_ID_BASE(IceBallBase, EatIn)
    // StateID_EatNow            Address: 0x101F8620
    // initializeState_EatNow    Address: 0x02180C1C
    // executeState_EatNow       Address: 0x02180C20
    // finalizeState_EatNow      Address: 0x02180C24
    DECLARE_STATE_VIRTUAL_ID_BASE(IceBallBase, EatNow)

    // Address: 0x02180C28
    virtual void hitDrcTouch()
    {
        if (!isState(StateID_Kill)) {
            removeCc();
            vanishEffect_();
            changeState(StateID_Kill);
        }
        GameAudio::getAudioObjMap()->startSound("SE_OBJ_PNGN_ICEBALL_DISAPP", mPos);
        GameAudio::getAudioObjMap()->startSound("SE_EMY_CMN_TOUCH_DISAPPEAR", mPos,
        nw::snd::OutputLine::OUTPUT_LINE_DRC|nw::snd::OutputLine::OUTPUT_LINE_MAIN);
    }

    // Address: 0x02180D44
    virtual bool initialize_()
    {
        return true;
    }

    // Address: 0x02180D4C
    virtual void initializeMoveSpeed_();

    // Address: 0x021802F0
    virtual bool checkBg_();

    // Address: 0x02180D7C
    virtual bool iceEffect_()
    {
        return mEffect.createEffect(RP_Cmn_Iceball_0, &mPos);
    }

    // Address: 0x02180D94
    virtual u32 getFadeOutTime_() const
    {
        return 24;
    }

    // Address: 0x02180D9C
    virtual f32 getLightRad_() const
    {
        return 120.0f;
    }

    // Address: 0x0217FCD0
    void vanishEffect_();

    // TODO: pure inline in 0x02181DF0
    void kill();

    // TODO: inlined into kill
    void vanishSE_();

    // TODO: inline?
    bool checkHitBlackPakkun_();

protected:
    WaterType                   mWaterType;
    u32                         _17cc;
    sead::Vector3f              _17d0;
    u32                         mKillTimer;
    EatCallback                 mEatCallback;
    ChibiEatCallback            mChibiEatCallback;
    CircleLightMask             mLightMask;
    f32                         mLightRadius;
    Angle3                      mEffectAngle;
    LevelEffect                   mEffect;
    LevelDynamicLight                       mLight;
    Collision         mCollisionCheckDrcTouch;
    IceBallDrcTouchCallBack     mDrcTouchCallback;
    u8                          _1a40[4];
};
static_assert(sizeof(IceBallBase) == 0x1A40, "IceBallBase size mismatch");
