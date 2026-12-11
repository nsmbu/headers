#pragma once

#include <collision/DrcTouchCallBack.h>
#include <enemy/EnemyBoyonMgr.h>
#include <actor/EatCallback.h>
#include <effect/LevelEffect.h>
#include <enemy/CarryEnemyBase.h>
#include <enemy/EnemyChibiEatCallback.h>

/*
Shell::yoshiFumiScoreSet(PlayerBase*)

Shell::checkWater_(bool)

Shell::checkInsideBg_()
Shell::landEffectProc_()
Shell::calcShellMatrixRT_(sead::Matrix34<float>*) const

Shell::vsPlayerHitCheckImpl_(Collision*, Collision*)
Shell::checkFumare_(Collision*, Collision*)
Shell::checkKickSlide_(Collision*, Collision*)
Shell::checkFumareDead_(EnemyFumiProc::FumiResult, Collision*)
Shell::setShellSleepAction_(sead::Vector2<float> const&, bool, Dir, int, int)
Shell::checkTwoKick_(Actor*)
Shell::setKickSlide_(Collision*, Collision*, bool)
Shell::ccCheckKillEachOther_(Collision*, Collision*)

Shell::setShellSlideActionKickDamage_(Collision const&)

Shell::setShellSleepActionDamage_(Collision const*, sead::Vector2<float> const&, bool, Dir)

Shell::throwByOther(Dir)
Shell::setThrowSlideSpeed_(Actor const*, bool)
Shell::setCarryReleaseActionDrop_(Actor const*)
Shell::setCarryReleaseActionThrow_(Actor const*, bool)
Shell::cullCheck()
Shell::setKickSlideSpeed_(Actor*, bool)

Shell::clearShellMugenCombo_()

Shell::slideSpin_()
Shell::kickSE(int) const
Shell::kickEffect(sead::Vector3<float> const&) const
Shell::kickEffect(sead::Vector2<float> const&) const
Shell::turnReverseProc(Angle, bool, bool)
Shell::turnWakeUpProc(Angle, Angle)

Shell::startTouchDrcImpl_()
Shell::checkShellMugenCombo_(PlayerBase const*)
Shell::calcPlayerNoDamageTimer_(PlayerBase const*, bool) const
Shell::setShellSlideActionKick_(Actor*, bool)
Shell::setJumpTrampoline_()
Shell::setFootLandSpeedY_()

Shell::checkShellMugenComboContinue_()

Shell::setShellMugenComboFailedSpeed_()
Shell::updateFollowEffectSlideBlur_()
Shell::checkAvailableShellAction_() const
Shell::setShellSlideAction_(sead::Vector2<float> const&)
Shell::setShellSlideActionThrow_(Actor const*)

Shell::checkWaterImpl_(bool)

Shell::updateFollowEffectSlideLand_(UtAttr)
Shell::getEffectLabelLanding_(UtAttr) const
Shell::getEffectLabelSlideLand_(UtAttr) const

Shell::getDrawRange(sead::BoundBox2<float>*)

Shell::isModeSlide() const

ShellEatCallback::ShellEatCallback(UniqueID)
ShellEatCallback::ShellEatCallback(UniqueID)
ShellEatCallback::setEatSpitOut(Actor*)
*/

// vtbl Address: 0x100A6520
class ShellDrcTouchCallBack : public DrcTouchCallBack
{
public:
    ShellDrcTouchCallBack()
        : _4(0)
    {
    }

    // Address: 0x024520F4
    bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
    // Address: 0x0245213C
    void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos) override;

protected:
    u32 _4;
};
static_assert(sizeof(ShellDrcTouchCallBack) == 0x8, "ShellDrcTouchCallBack size mismatch");

//
class ShellEatCallback : public EatCallback
{
    // TODO
};

// vtbl Address: 0x100A6578
class Shell : public CarryEnemyBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA158
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA154
    SEAD_RTTI_OVERRIDE(Shell, CarryEnemyBase);

public:
    enum State
    {
        cState_Invalid = -1,
        cState_InShell = 0,
        cState_Walking = 1,
        cState_Flying = 2,
    };

    struct WaterCheckInfo
    {
        u8             _0;
        sead::Vector2f _4;
        u32            _c;
    };
    static_assert(sizeof(WaterCheckInfo) == 0x10, "WaterCheckInfo size mismatch");

    enum FormType // TODO: might be State
    {
        
    };

public:
    // Address: 0x024521A0
    Shell(const ActorCreateParameter& param);
    // Address: 0x02459724
    ~Shell() override;

    // Address: 0x02452EAC
    void postCreate(MainState state) override;
    // Address: 0x02452F34
    bool preExecute() override;
    // Address: 0x024536AC
    void postExecute(MainState state) override;

    // Address: 0x024561A4
    void blockHitInit() override;

    // Address: 0x02456948
    void setCarryFall(Actor*, s32) override;

    // Address: 0x0245766C
    void allEnemyDeathEffSet() override;
    
    // Address: 0x0245970C
    void waterSplashEffect(const sead::Vector3f&) override;
    // Address: 0x02459710
    void yoganSplashEffect(const sead::Vector3f&) override;
    // Address: 0x02459714
    void poisonSplashEffect(const sead::Vector3f&) override;

    // Address: 0x024573D4
    void beginFunsui() override;
    // Address: 0x02457508
    void endFunsui(f32 speed_y) override;
    // Address: 0x024596E4
    bool isFunsui() const override;

public:
    // Address: 0x024572C4
    bool switchOffJump() override;

    // Address: 0x024562C4
    void setIceAnm() override;

    // Address: 0x0245634C
    void returnStateIce() override;

    // Address: 0x02453824
    bool etcDamageCheck(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x02455398
    void normalVsEnHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x02454D04
    void normalVsPlHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x02454D08
    void normalVsYoshiHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x024558CC
    void normalVsChibiHitCheck(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x02455CE4
    bool hitCallbackSlip(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x024557D8
    bool hitCallbackSpin(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x024557BC
    bool hitCallbackHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x024557D4
    bool hitCallbackYoshiHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x02455E2C
    bool hitCallbackPenguinSlide(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x024557F0
    bool hitCallbackShell(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x02455958
    bool hitCallbackChibiLight(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x02456674
    void fumiJumpSet(PlayerBase* player) const override;
    // Address: 0x02456750
    void fumiScoreSet(PlayerBase* player) override;
    // Address: 0x0245963C
    void yoshiFumiScoreSet(PlayerBase* player) override;
    // Address: 0x024567B4
    void fumiSE(const PlayerBase& player) const override;

    // StateID_DieFall          Address: 0x10207350
    // initializeState_DieFall  Address: 0x024589F8
    // executeState_DieFall     Address: 0x02458B50
    // finalizeState_DieFall    Address: 0x02458C44
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(Shell, DieFall);

    // Address: 0x02456B04
    void setCarryReleaseActionDrop_(const Actor* player) override;
    // Address: 0x02456B20
    void setCarryReleaseActionThrow_(const Actor* player, bool hard) override;

    // StateID_CarryMove            Address: 0x1020729C
    // initializeState_CarryMove    Address: 0x02457AE8
    // executeState_CarryMove       Address: 0x02457B90
    // finalizeState_CarryMove      Address: 0x02457CB4
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(Shell, CarryMove);

    // StateID_Sleep                Address: 0x10207278
    // initializeState_Sleep        Address: 0x024576E0
    // executeState_Sleep           Address: 0x02457788
    // finalizeState_Sleep          Address: 0x02457A90
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(Shell, Sleep);

    virtual void changeFormCallback_(FormType, FormType) = 0;

    // Address: 0x02452A3C
    virtual void setYoshiEatSpitOutImpl_(Actor*);
    // Address: 0x02454E04
    virtual void setNonDeadFumareAction_(/* EnemyFumiProc::FumiResult, Collision*, Collision* */);
    // Address: 0x02455F5C
    virtual u32 startTouchDrcImpl_(Collision*, const sead::Vector2f&);

    // Address: 0x02459624
    virtual void setHitCcTurn_();
    
    // Address: 0x02459628
    virtual void setAfterSleepState();
    
    // Address: 0x0245962C
    virtual bool isDeathShell() const;
    
    // Address: 0x02459634
    virtual u32 turnProc(); // TODO: retval
    
    // Address: 0x024564F0
    virtual bool countDownSleep();
    
    // Address: 0x02459640
    virtual bool isBlockHitDeath() const;
    
    // Address: 0x02459648
    virtual bool isFumiInvalid() const;
    
    // Address: 0x02456EE4
    virtual bool checkCullingSlideShell_();

    virtual void* getBgPointData() = 0; // TODO: retval

    // Address: 0x024575AC
    virtual EffectLabel getEffectLabelLanding_();
    
    // Address: 0x024596EC
    virtual EffectLabel getEffectLabelWaterIn_();

    // Address: 0x024596F4
    virtual EffectLabel getEffectLabelPoison_();
    
    // Address: 0x024596FC
    virtual EffectLabel getEffectLabelLava_();
    
    // Address: 0x02459704
    virtual EffectLabel getEffectLabelSlideHitWall_();

    // Address: 0x024575C0
    virtual EffectLabel getEffectLabelSlideLand_();

    virtual EffectLabel getEffectLabelSlideBlur_() = 0;

    virtual EffectLabel getEffectLabelSlideBlurSakasa_() = 0;

    // Address: Deleted
    virtual void setEffectSlideHitWall_(const sead::Vector3f& pos) const;
    
    // StateID_Slide                    Address: 0x102072C0
    // initializeState_Slide            Address: 0x02457CE8
    // executeState_Slide               Address: 0x02457F60
    // finalizeState_Slide              Address: 0x02458368
    DECLARE_STATE_VIRTUAL_ID_BASE(Shell, Slide)

    // StateID_Wakeup                   Address: //!!
    // initializeState_Wakeup           Address: 0x02458614
    // executeState_Wakeup              Address: 0x02458680
    // finalizeState_Wakeup             Address: 0x02459718
    DECLARE_STATE_VIRTUAL_ID_BASE(Shell, Wakeup)

    // StateID_WakeupTurn               Address: //!!
    // initializeState_WakeupTurn       Address: 0x02458754
    // executeState_WakeupTurn          Address: 0x02458794
    // finalizeState_WakeupTurn         Address: 0x0245971C
    DECLARE_STATE_VIRTUAL_ID_BASE(Shell, WakeupTurn)

    // StateID_WakeupReverse            Address: //!!
    // initializeState_WakeupReverse    Address: 0x0245887C
    // executeState_WakeupReverse       Address: 0x024588D8
    // finalizeState_WakeupReverse      Address: 0x02459720
    DECLARE_STATE_VIRTUAL_ID_BASE(Shell, WakeupReverse)

public:
    ShellDrcTouchCallBack getDrcTouchCallback() const
    {
        return mDrcTouchCallback;
    }

protected:
    State                  mState;
    State                  mPreviousState;
    sead::Vector3u         _18c0;
    u32                    _18cc;
    u32                    _18d0;
    u32                    _18d4;
    u16                    _18d8;
    bool                   _18da;
    u8                     _18db;
    u32                    _18dc;
    bool                   mBig;
    bool                   _18e1;
    u8          	       _18e2;
    u8                     _18e3;
    f32                    _18e4;
    UniqueID               _18e8;
    u32                    _18ec;
    bool                   _18f0;
    u8                     _18f1;
    u8                     _18f2;
    u8                     _18f3;
    u32                    _18f4;
    u32                    _18f8;
    u32                    _18fc;
    u32                    _1900;
    u32                    _1904;
    u32                    _1908;
    u32                    _190c;
    u32                    _1910;
    ShellEatCallback       mEatCallback;
    ChibiEatCallback       mChibiEatCallback;
    ShellDrcTouchCallBack  mDrcTouchCallback;
    EnemyBoyonMgr          mBoyonMgr;
    u8                     _1984;
    u8                     _1985;
    u8                     _1986;
    u8                     _1987;
    u32                    _1988;
    u8                     _198c;
    u8                     _198d;
    u8                     _198e;
    u8                     _198f;
    u32                    _1990;
    u32                    _1994;
    f32                    _1998;
    f32                    _199c;
    u8                     _19a0;
    u8                     _19a1;
    u8                     _19a2;
    u8                     _19a3;
    u32                    _19a4;
    WaterCheckInfo         _19a8;
    bool                   _19b8;
    u8                     _19b9;
    u8                     _19ba;
    u8                     _19bb;
    LevelEffect            _19bc;
    LevelEffect            _1a24;
    u8                     _1a8c;
    u8                     _1a8d;
    u8                     _1a8e;
    u8                     _1a8f;
};
static_assert(sizeof(Shell) == 0x1A90, "Shell size mismatch");
