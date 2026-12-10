#pragma once

#include <actor/ChibiEatCallback.h>
#include <actor/EatCallback.h>
#include <actor/Profile.h>
#include <collision/DrcTouchCallBack.h>
#include <effect/LevelEffect.h>
#include <enemy/Enemy.h>
#include <enemy/EnemyBoyonMgr.h>
#include <graphics/LevelDynamicLight.h>

class AnimModelBase;

// vtbl Address: 0x1005CDF4
class Birikyu : public Enemy
{
public:
    // vtbl Address: 0x1005CD9C
    class BirikyuDrcTouchCallBack : public DrcTouchCallBack
    {
    public:
        // Address: 0x022CF75C
        bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
        // Address: 0x022CF7E8
        void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos) override;
    };
    static_assert(sizeof(BirikyuDrcTouchCallBack) == sizeof(DrcTouchCallBack));

public:
    // Address: 0x1005CC30
    static const ActorData cActorCreateInfo;

    // Address: 0x1005CC54
    static const Collision::CollisionData cCollisionData;
    // Address: 0x1005CD70
    static const Collision::CollisionData cDrcCollisionData;

public:
    Birikyu(const ActorCreateParameter& param)
        : Enemy(param)
        , _18fc(0)
        , _1900(0.0f)
        , mEatCallback(mUniqueID)
        , mChibiYoshiEatData(mUniqueID)
        , mBoyonMgr(this)
        , mTouchTimer(0)
        , mIsTouchDone(false)
    { }

    ~Birikyu() override { }

    // Address: 0x022CE4B0
    Result create() override;
    // Address: 0x022CE7C8
    bool execute() override;
    // Address: 0x022CE9B4
    bool draw() override;
    // Address: 0x022D00E8
    Result destroy() override;

    // Address: 0x022CF414
    bool createIceActor() override;

    // Address: 0x022CE9E8
    void normalVsPlHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022CED00
    void normalVsYoshiHitCheck(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x022D0100
    bool hitCallbackWireNet(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022D00F0
    bool hitCallbackHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022CEBDC
    bool hitCallbackPenguinSlide(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022D00F8
    bool hitCallbackCannon(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022CEB74
    bool hitCallbackFire(Collision* cc_self, Collision* cc_other) override;

    // StateID_DieFall          Address: 0x101FEFFC
    // initializeState_DieFall  Address: 0x022CF174
    // executeState_DieFall     Address: 0x022CF39C
    // finalizeState_DieFall    Address: 0x022D0110
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(Birikyu, DieFall)

    // Address: Deleted
    virtual void deleteReady();
    // Address: 0x022CF4C8
    virtual void initialize();

    // Address: Deleted
    void genParamGUI(sead::hostio::Context*);

    // Address: 0x022CE0E0
    void calcEffectPos();

    // Address: 0x022CE134
    void calcMdlBase();

protected:
    // Address: 0x022CE1F4
    void calcMdl_();

public:
    // Address: 0x022CE250
    void createMdl();

    // Address: 0x022CE40C
    void startFaceAnime();

    // Address: 0x022CE794
    void calcMdl();

    // Address: 0x022CEE94
    void yurayuraMove();

    // Address: 0x022CF13C
    void startFaceAnimeInverse();

    // Address: 0x022CF624
    void actorDrcTouch_();

public:
    // StateID_Wait             Address: 0x101FEF88
    // initializeState_Wait     Address: 0x022CEDC4
    // executeState_Wait        Address: 0x022CEECC
    // finalizeState_Wait       Address: 0x022D0108
    DECLARE_STATE_ID(Birikyu, Wait)
    // StateID_Attack           Address: 0x101FEFA8
    // initializeState_Attack   Address: 0x022CEF04
    // executeState_Attack      Address: 0x022CEFB0
    // finalizeState_Attack     Address: 0x022D010C
    DECLARE_STATE_ID(Birikyu, Attack)
    // StateID_Stun             Address: 0x101FEFC8
    // initializeState_Stun     Address: 0x022CF028
    // executeState_Stun        Address: 0x022CF0D0
    // finalizeState_Stun       Address: 0x022CF168
    DECLARE_STATE_ID(Birikyu, Stun)

protected:
    AnimModelBase*          mAnimModel;
    sead::Vector3f          mEffectPos;
    LevelEffect             mEffect;
    s32                     mAttackTimer;
    u32                     _18fc;
    f32                     _1900;
    EatCallback             mEatCallback;
    ChibiEatCallback        mChibiYoshiEatData;
    LevelDynamicLight       mLight;
    u8                      _1994; // bool?
    Collision               mCollisionCheck2;
    BirikyuDrcTouchCallBack mDrcTouchCallback;
    EnemyBoyonMgr           mBoyonMgr;
    s32                     mTouchTimer;
    bool                    mIsTouchDone;
    u8                      _1ae9[0x1AF0 - 0x1AE9];
};
static_assert(sizeof(Birikyu) == 0x1AF0, "Birikyu size mismatch");
