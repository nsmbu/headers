#pragma once

#include <actor/EatCallback.h>
#include <actor/Profile.h>
#include <collision/DrcTouchCallBack.h>
#include <effect/LevelEffect.h>
#include <enemy/Enemy.h>
#include <enemy/EnemyBoyonMgr.h>
#include <enemy/EnemyChibiEatCallback.h>

/*
GetKotonProfileID()
KotonProfile::KotonProfile()
KotonProfile::KotonProfile()
ActorBase* TActorFactory<Koton>(ActorCreateParameter const&)
GetGroupKotonProfileID()
GroupKotonProfile::GroupKotonProfile()
GroupKotonProfile::GroupKotonProfile()
KotonProfile::genMessage(sead::hostio::Context*)
GroupKotonProfile::genMessage(sead::hostio::Context*)
Koton::initializeState_Wait()
Koton::executeState_Wait()
Koton::finalizeState_Wait()
Koton::initializeState_Attack()
Koton::executeState_Attack()
Koton::finalizeState_Attack()
Koton::initializeState_FreeFall()
Koton::executeState_FreeFall()
Koton::finalizeState_FreeFall()
Koton::initializeState_Stop()
Koton::executeState_Stop()
Koton::finalizeState_Stop()
Koton::createMdl()
Koton::calcMdl_()
Koton::calcMdl()
Koton::calcMdlBase()
Koton::Rolling()
Koton::fillRoll()
Koton::calcFirstVy(int, float)
Koton::updateBlurEffect()
Koton::updateVy()
Koton::updateVx()
Koton::getJumpOffset()
Koton::actorDrcTouch_()
*/

class AnimModelBase;
typedef AnimModelBase AnimModel;

// vtbl Address: 0x100906AC
class Koton : public Enemy
{
    // No RTTI override

public:
    // vtbl Address: 0x10090654
    class KotonDrcTouchCallBack : public DrcTouchCallBack
    {
    public:
        // Address: 0x023D5334
        bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
        // Address: 0x023D53C0
        void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos) override;
    };
    static_assert(sizeof(KotonDrcTouchCallBack) == sizeof(DrcTouchCallBack), "Koton::KotonDrcTouchCallBack size mismatch");

public:
    // Address: 0x100904E0
    static const ActorData cActorCreateInfo;

public:
    inline Koton(const ActorCreateParameter& param)
        : Enemy(param)
        , mEatCallback(mUniqueID)
        , mChibiYoshiEatData(mUniqueID)
        , _1908(0)
        , mBoyonMgr(this)
    {
        _188d = 0;
    }

    // Address: 0x023D5DD8
    ~Koton() override { }

protected:
    // Address: 0x023D3B10
    Result create() override;
    // Address: 0x023D3F30
    bool execute() override;
    // Address: 0x023D3FF0
    bool draw() override;
    // Address: 0x023D5E70
    Result destroy() override;

public:
    // Address: 0x023D41F4
    void normalVsYoshiHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023D411C
    bool hitCallbackPenguinSlide(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023D408C
    bool hitCallbackShell(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023D4024
    bool hitCallbackFire(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023D5E78
    bool hitCallbackIce(Collision* cc_self, Collision* cc_other) override;

    // StateID_DieFall          Address: 0x102045CC
    // initializeState_DieFall  Address: 0x023D4F0C
    // executeState_DieFall     Address: 0x023D50A4
    // finalizeState_DieFall    Address: 0x023D5EA8
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(Koton, DieFall)

protected:
    // Address: 0x023D37A8
    virtual void initializeKindGroup();
    // Address: Deleted (nullsub)
    virtual void deleteReady();
    // Address: 0x023D5114
    virtual void initialize();

protected:
    AnimModel*              mAnimModel;
    u32                     mJumpTimer;
    u32                     _1888;
    bool                    mJumpLeft;
    u8                      _188d;
    f32                     _1890;
    f32                     _1894;
    EatCallback             mEatCallback;
    ChibiEatCallback        mChibiYoshiEatData;
    u32                     _18e0;
    sead::Vector3f          _18e4;
    f32                     _18f0;
    u8                      _18f4;
    f32                     _18f8;
    sead::Vector3f          _18fc;
    u8                      _1908;
    f32                     _190c;
    u32                     _1910;
    u32                     _1914;
    f32                     _1918;
    EffectBase              mEffect1;
    LevelEffect             mEffect2;
    u32                     _19c4;
    Collision               mCollision2;
    KotonDrcTouchCallBack   mDrcTouchCallback;
    EnemyBoyonMgr           mBoyonMgr;
};
static_assert(sizeof(Koton) == 0x1B18, "Koton size mismatch");
