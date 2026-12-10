#pragma once

#include <actor/Profile.h>
#include <collision/DrcTouchCallBack.h>
#include <effect/LevelEffect.h>
#include <enemy/CarryEnemyBase.h>
#include <enemy/EnemyBoyonMgr.h>
#include <enemy/EnemyChibiEatCallback.h>
#include <enemy/EnemyEatCallback.h>
#include <graphics/LevelDynamicLight.h>
#include <map_obj/MaskDraw.h>

// vtbl Address: 0x1005D73C
class BombheiDrcTouchCallBack : public DrcTouchCallBack
{
public:
    BombheiDrcTouchCallBack()
        : _4(0)
    {
    }

    // Address: 0x022D053C
    bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
    // Address: 0x022D0584
    void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos) override;

protected:
    u32 _4;
};
static_assert(sizeof(BombheiDrcTouchCallBack) == 8);

class InterpolateAnimModelBase;
class ModelRes;

// vtbl Address: 0x1005D794
class Bombhei : public CarryEnemyBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9F80
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9FC4
    SEAD_RTTI_OVERRIDE(Bombhei, CarryEnemyBase)

public:
    enum AnimType
    {
        cAnimType_Walk = 0,
        cAnimType_Stop,
        cAnimType_Carry,
        cAnimType_Frozen,
    };

public:
    /**
     * @brief [1.0f, -1.0f]
     * @warning Only indexable with `cDir_Right` and `cDir_Left`. Anything else is out of bounds.
     * @par Address: 0x101E9F8C
     */
    static const f32 cJumpSpeedX[cDir_NumX];

    // Address: 0x1005D49C
    static const ActorData cActorCreateInfo;

public:
    // Address: 0x022D0334
    Bombhei(const ActorCreateParameter& param);
    ~Bombhei() override { }

    // Address: 0x022D159C
    Result create() override;
    // Address: 0x022D19B8
    bool execute() override;
    // Address: 0x022D1BD0
    bool draw() override;
    // Address: 0x022D1C38
    Result destroy() override;

    // Address: 0x022D2F48
    void blockHitInit() override;

    // Address: 0x022D3C3C
    bool checkPoisonDamage_(f32 surface_pos_y) override;

    // Address: 0x022D3F08
    void allEnemyDeathEffSet() override;
    // Address: 0x022D3F60
    void waterSplashEffect(const sead::Vector3f&) override;
    // Address: 0x022D3F74
    void yoganSplashEffect(const sead::Vector3f&) override;
    // Address: 0x022D3F88
    void poisonSplashEffect(const sead::Vector3f&) override;

    // Address: 0x022D42A8
    bool switchOffJump() override;

    // Address: 0x022D2D10
    bool createIceActor() override;
    // Address: 0x022D2F28
    void returnStateIce() override;

    // Address: 0x022D7BD4
    void updateByOther() override;

    // Address: 0x022D2B20
    bool etcDamageCheck(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x022D2274
    void normalVsEnHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022D24B0
    void normalVsYoshiHitCheck(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x022D2B10
    bool hitCallbackSpin(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022D26AC
    bool hitCallbackHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022D280C
    bool hitCallbackYoshiHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022D2928
    bool hitCallbackFire(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022D2AB4
    bool hitCallbackIce(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022D2A00
    bool hitCallbackYoshiFire(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x022D214C
    void fumiScoreSet(PlayerBase*) override;

    // StateID_DieFall          Address: 0x101FF288
    // initializeState_DieFall  Address: 0x022D6074
    // executeState_DieFall     Address: 0x022D60A8
    // finalizeState_DieFall    Address: 0x022D60AC
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(Bombhei, DieFall)
    // StateID_Ice          Address: 0x101FF2AC
    // initializeState_Ice  Address: 0x022D60B0
    // executeState_Ice     Address: 0x022D60C0
    // finalizeState_Ice    Address: 0x022D60C4
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(Bombhei, Ice)

    // Address: 0x022D1FBC
    void fumiCallbackNormal_(Actor*) override;
    // Address: 0x022D20EC
    void fumiCallbackSpin_(Actor*) override;
    // Address: 0x022D1C94
    void plHitCheckNormal_(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022D30E0
    void setKick_(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022D4450
    void setCarryReleaseActionDrop_(const Actor* player) override;
    // Address: 0x022D4468
    void setCarryReleaseActionThrow_(const Actor* player, bool hard) override;

    // StateID_CarryMove            Address: 0x101FF21C
    // initializeState_CarryMove    Address: 0x022D512C
    // executeState_CarryMove       Address: 0x022D5170
    // finalizeState_CarryMove      Address: 0x022D5290
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(Bombhei, CarryMove)
    // StateID_Sleep                Address: 0x101FF264
    // initializeState_Sleep        Address: 0x022D5E74
    // executeState_Sleep           Address: 0x022D5F1C
    // finalizeState_Sleep          Address: 0x022D6068
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(Bombhei, Sleep)
    // StateID_Throw                Address: 0x101FF240
    // initializeState_Throw        Address: 0x022D5BF0
    // executeState_Throw           Address: 0x022D5CC0
    // finalizeState_Throw          Address: 0x022D5E58
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(Bombhei, Throw)

    // Address: 0x022D3F9C
    virtual s32 startTouchDrcImpl_(Collision*, const sead::Vector2f&);

protected:
    // Address: 0x022D0C5C
    void createModel_();

    // Address: 0x022D0E28
    void setBcDataCannon_();
    // Address: 0x022D0EE0
    void setBcDataNormal_();

    // Address: 0x022D0F90
    void setStartState_();
    
    // Address: 0x022D128C
    void calcMdl_();

    // Address: 0x022D17D8
    void updateIgnite_();
    // Address: 0x022D18BC
    void setFollowEffectIgnite_();

    // Address: 0x022D0D70
    void setBcStatusCannon_();
    // Address: 0x022D315C
    void clearBcStatus_();

    // Address: 0x022D31D0
    void setInitCannonSpeed_();

    // Address: 0x022D3434
    bool turnAngleY_(Dir, s32);

    // Address: Deleted
    void ccCheckNoHit_(Collision* cc_self, Collision* cc_other);
    // Address: Deleted
    void ccCheckBomb_(Collision* cc_self, Collision* cc_other);
    // Address: Deleted
    void ccCheckIgnite_(Collision* cc_self, Collision* cc_other);

    // Address: 0x022D05E8
    bool isIgnite_() const;
    // Address: 0x022D05FC
    void igniteReady_();
    // Address: 0x022D2898
    void setHitFireIgnite_(Dir);
    // Address: 0x022D2A40
    void stopIgnite_();

    // Address: 0x022D4D2C
    void setAnim_(AnimType, f32 blend_duration, bool blend);

    // Address: 0x022D3590
    void followPointLight_(const sead::Vector3f& pos);

    // Address: 0x022D3470
    void destroyBg_();

    // Address: 0x022D3638
    bool checkGround_() const;

    // Address: 0x022D3750
    void initializeBaramakiBombhei_();

    // Address: 0x022D3DA8
    void setEffectLanding_(bool);
    // Address: 0x022D4408
    void setFootLandSpeedY_();

    // Address: 0x022D4480
    bool setInnerDrcBlockDeathAction_();

    // Address: 0x022D43CC
    void setJumpTrampoline_();

public:
    // StateID_Walk                         Address: 0x101FF0A8
    // initializeState_Walk                 Address: 0x022D46CC
    // executeState_Walk                    Address: 0x022D4790
    // finalizeState_Walk                   Address: 0x022D7BD8
    DECLARE_STATE_ID(Bombhei, Walk)
    // StateID_Turn                         Address: 0x101FF0C8
    // initializeState_Turn                 Address: 0x022D48C0
    // executeState_Turn                    Address: 0x022D48DC
    // finalizeState_Turn                   Address: 0x022D7BDC
    DECLARE_STATE_ID(Bombhei, Turn)
    // StateID_Wakidashi                    Address: 0x101FF0E8
    // initializeState_Wakidashi            Address: 0x022D4960
    // executeState_Wakidashi               Address: 0x022D4BC8
    // finalizeState_Wakidashi              Address: 0x022D4C20
    DECLARE_STATE_ID(Bombhei, Wakidashi)
    // StateID_IceLump                      Address: 0x101FF108
    // initializeState_IceLump              Address: 0x022D4C78
    // executeState_IceLump                 Address: 0x022D7BE0
    // finalizeState_IceLump                Address: 0x022D4D1C
    DECLARE_STATE_ID(Bombhei, IceLump)
    // StateID_Cannon                       Address: 0x101FF128
    // initializeState_Cannon               Address: 0x022D4D2C
    // executeState_Cannon                  Address: 0x022D4DA4
    // finalizeState_Cannon                 Address: 0x022D4F28
    DECLARE_STATE_ID(Bombhei, Cannon)
    // StateID_Explode                      Address: 0x101FF148
    // initializeState_Explode              Address: 0x022D4F5C
    // executeState_Explode                 Address: 0x022D5048
    // finalizeState_Explode                Address: 0x022D7BE4
    DECLARE_STATE_ID(Bombhei, Explode)
    // StateID_CarryByKoopaJr               Address: 0x101FF168
    // initializeState_CarryByKoopaJr       Address: 0x022D52D0
    // executeState_CarryByKoopaJr          Address: 0x022D53FC
    // finalizeState_CarryByKoopaJr         Address: 0x022D5764
    DECLARE_STATE_ID(Bombhei, CarryByKoopaJr)
    // StateID_BaramakiByKoopaJr            Address: 0x101FF188
    // initializeState_BaramakiByKoopaJr    Address: 0x022D57A4
    // executeState_BaramakiByKoopaJr       Address: 0x022D58DC
    // finalizeState_BaramakiByKoopaJr      Address: 0x022D5BB0
    DECLARE_STATE_ID(Bombhei, BaramakiByKoopaJr)
    // StateID_Kick                         Address: 0x101FF1A8
    // initializeState_Kick                 Address: 0x022D60FC
    // executeState_Kick                    Address: 0x022D622C
    // finalizeState_Kick                   Address: 0x022D6404
    DECLARE_STATE_ID(Bombhei, Kick)
    // StateID_AfterIce                     Address: 0x101FF1C8
    // initializeState_AfterIce             Address: 0x022D6410
    // executeState_AfterIce                Address: 0x022D6448
    // finalizeState_AfterIce               Address: 0x022D7BE8
    DECLARE_STATE_ID(Bombhei, AfterIce)
    // StateID_KameckIcicle                 Address: 0x101FF1E8
    // initializeState_KameckIcicle         Address: 0x022D65CC
    // executeState_KameckIcicle            Address: 0x022D7BEC
    // finalizeState_KameckIcicle           Address: 0x022D6634
    DECLARE_STATE_ID(Bombhei, KameckIcicle)

    // Address: 0x022D031C
    u32 getParamActionType() const;
    // Address: 0x022D05C0
    u32 getParamWakiDokanDir() const;

    // Address: 0x022D0680
    void ignite();
    // Address: 0x022D0A30
    void explode();

    // Address: 0x022D06D8
    void changeJrDelightState();

    // Address: 0x022D1220
    void getNodeWorldMatrix(sead::Matrix34f*,  const sead::SafeString&) const;

    // Address: 0x022D3CEC
    void createBombEffect() const;

    // Address: 0x022D3C58
    void setReleaseKameckIcicleAction();

    // Address: Deleted
    static void ccCallback(Collision* cc_self, Collision* cc_other);
    // Address: 0x022D0864
    static void explodeCcCallback(Collision* cc_self, Collision* cc_other);
    // Address: Deleted
    static void explodeVsKoopaJrFloorCcCheck(Collision* cc_self, Collision* cc_other);

    void setJump()
    {
        mSpeed.set(cJumpSpeedX[mDirection], 3.0f, 0.0f);
    }

    bool isBaramakiState() const
    {
        return isState(StateID_BaramakiByKoopaJr);
    }

    bool isExplodeState() const
    {
        return isState(StateID_Explode);
    }

protected:
    InterpolateAnimModelBase*   mBlendModel;
    ModelRes*                   mModelRes;
    s32                         mCurrentSklAnimIndex;
    sead::BitFlag16             mBombheiFlag;
    EnemyEatCallback            mEatCallback;
    EnemyChibiEatCallback       mChibiYoshiEatData;
    u32                         mBehaviorType;
    u32                         mCannonDirection;
    u32                         _1918;
    s32                         mSpawnTimer;
    s32                         mFuseTimer;
    s32                         mDeleteTimer;
    u32                         _1928;
    bool                        mIsEffectCreated;
    u8                          _192d;
    sead::Vector3f              _1930;
    u32                         mCoinsLeftToSpawn; 
    f32                         mLightAttenuation;
    CircleLightMask             mLightMask;
    LevelDynamicLight           mLight;
    LevelEffect                 mEffect;
    EnemyBoyonMgr               mBoyonMgr;
    BombheiDrcTouchCallBack     mDrcTouchCallback;
    f32                         _1a44;
    ActorState*                 mKoopaJr;
    Collision                   mCollisionCheck2;
    u8                          _1b74;
    u8                          _1b75;
    u32                         mKoopaJrBombId;
    u32                         _1b7c[4 / sizeof(u32)];
};
static_assert(sizeof(Bombhei) == 0x1B80, "Bombhei size mismatch");
