#pragma once

#include <actor/Profile.h>
#include <collision/DrcTouchCallBack.h>
#include <enemy/CarryEnemyBase.h>
#include <enemy/EnemyBoyonMgr.h>

/*
MechaKoopa::startTouchDrcImpl_(Collision*, sead::Vector2<float> const&)

MechaKoopa::createModel_()
MechaKoopa::calcCcOffset_()
MechaKoopa::initializeSleepTimer_()
MechaKoopa::calcModel_()

MechaKoopa::isActiveAction_() const
MechaKoopa::playWalkSE_() const
MechaKoopa::setAnim_(MechaKoopa::AnimType)

MechaKoopa::mechaFumiEffect_()

MechaKoopa::etcDamageCheck(Collision*, Collision*)
MechaKoopa::setEffectLanding_(bool)

MechaKoopa::countDownSleep_()
MechaKoopa::mechaFallBound_()

MechaKoopa::switchOffJump()

*/

// vtbl Address: 0x100945D4
class MechaKoopaDrcTouchCallBack : public DrcTouchCallBack
{
public:
    // Address: 0x023E8F9C
    bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
    // Address: 0x023E8FA4
    void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos) override;
};
static_assert(sizeof(MechaKoopaDrcTouchCallBack) == sizeof(DrcTouchCallBack), "MechaKoopaDrcTouchCallBack size mismatch");

class AnimModelBase;
typedef AnimModelBase AnimModel;
class ModelRes;

// vtbl Address: 0x10094064
class MechaKoopa : public CarryEnemyBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EAB30
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EAB34
    SEAD_RTTI_OVERRIDE(MechaKoopa, CarryEnemyBase)

public:
    // Address: 0x10093DD4
    static const ActorData cActorData;

    enum AnimType
    {
        
    };

public:
    // Address: 0x023E8A00
    MechaKoopa(const ActorCreateParameter& param);
    // Address: 0x023EBB00
    ~MechaKoopa() override { }

    // Address: 0x023E92E0
    Result create() override;
    // Address: 0x023E95CC
    bool execute() override;
    // Address: 0x023E9768
    bool draw() override;

    // Address: 0x023EA184
    void blockHitInit() override;

    // Address: 0x023EA364
    void waterSplashEffect(const sead::Vector3f&) override;
    // Address: 0x023EA378
    void yoganSplashEffect(const sead::Vector3f&) override;
    // Address: 0x023EA38C
    void poisonSplashEffect(const sead::Vector3f&) override;

    // Address: 0x023EA3A0
    bool switchOffJump() override;
    // Address: 0x023EA058
    bool createIceActor() override;
    // Address: 0x023EA104
    void setIceAnm() override;
    // Address: 0x023EBAF4
    void updateByOther() override;
    // Address: 0x023E9E90
    bool etcDamageCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023E99FC
    void normalVsEnHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023E9DD4
    bool hitCallbackSpin(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023E9B8C
    bool hitCallbackHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023E9D6C
    bool hitCallbackFire(Collision* cc_self, Collision* cc_other) override;

    // StateID_DieFall          Address: 0x10204D70
    // initializeState_DieFall  Address: 0x023EAEF0
    // executeState_DieFall     Address: 0x023EAF28
    // finalizeState_DieFall    Address: 0x023EAF64
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(MechaKoopa, DieFall)

    // Address: 0x023E979C
    void fumiCallbackNormal_(Actor*) override;
    // Address: 0x023E98C4
    void fumiCallbackSpin_(Actor*) override;
    // Address: 0x023E98D4
    void plHitCheckNormal_(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023E9990
    void plHitCheckSleep_(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023EA000
    void setKick_(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023EA4B0
    void setCarryReleaseActionDrop_(const Actor* player) override;
    // Address: 0x023EA4C8
    void setCarryReleaseActionThrow_(const Actor* player, bool hard) override;

    // StateID_CarryMove            Address: 0x10204D4C
    // initializeState_CarryMove    Address: 0x023EA834
    // executeState_CarryMove       Address: 0x023EA8A0
    // finalizeState_CarryMove      Address: 0x023EA99C
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(MechaKoopa, CarryMove)
    // StateID_Sleep                Address: 0x10204D28
    // initializeState_Sleep        Address: 0x023EA78C
    // executeState_Sleep           Address: 0x023EA7B4
    // finalizeState_Sleep          Address: 0x023EA824
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(MechaKoopa, Sleep)

    // StateID_Walk                 Address: 0x10204C94
    // initializeState_Walk         Address: 0x023EA4E0
    // executeState_Walk            Address: 0x023EA56C
    // finalizeState_Walk           Address: 0x023EBAF8
    DECLARE_STATE_ID(MechaKoopa, Walk)
    // StateID_Turn                 Address: 0x10204CB4
    // initializeState_Turn         Address: 0x023EA6C8
    // executeState_Turn            Address: 0x023EA6E4
    // finalizeState_Turn           Address: 0x023EBAFC
    DECLARE_STATE_ID(MechaKoopa, Turn)
    // StateID_Bound                Address: 0x10204CD4
    // initializeState_Bound        Address: 0x023EA9DC
    // executeState_Bound           Address: 0x023EAC0C
    // finalizeState_Bound          Address: 0x023EAD6C
    DECLARE_STATE_ID(MechaKoopa, Bound)
    // StateID_Wakeup               Address: 0x10204CF4
    // initializeState_Wakeup       Address: 0x023EADC4
    // executeState_Wakeup          Address: 0x023EAE54
    // finalizeState_Wakeup         Address: 0x023EAEE0
    DECLARE_STATE_ID(MechaKoopa, Wakeup)

protected:
    ModelRes*                   mModelRes;
    AnimModel*                  mAnimModel;
    u32                         mNextTurnTimer;
    u32                         mDownTimer;
    u32                         mCurrentAnim;
    u8                          _18cc;
    u8                          _18cd;
    MechaKoopaDrcTouchCallBack  mDrcTouchCallBack;
    EnemyBoyonMgr               mBoyonMgr;
    f32                         _18f4;
};
static_assert(sizeof(MechaKoopa) == 0x18F8, "MechaKoopa size mismatch");
