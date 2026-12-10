#pragma once

#include <map_obj/ChangeBlockCoin.h>
#include <graphics/AnimModel.h>
#include <actor/EatCallback.h>

class ActorCoinBase;

// vtbl Address: 0x100F1A90
class ActorCoinBaseEatCallback : public EatCallback
{
public:
    // Address: 0x026BF4E4
    ActorCoinBaseEatCallback(ActorCoinBase* coin, UniqueID owner_id);

    // Address: 0x026BF56C
    bool setEatTongue(Actor* yoshi) override;
    // Address: 0x026C1BC0
    bool setEatSpitOut(Actor* yoshi) override;
    // Address: 0x026BF644
    bool setEatGlupDown(Actor* yoshi) override;

protected:
    ActorCoinBase* mCoin;
};
static_assert(sizeof(ActorCoinBaseEatCallback) == 0x28, "ActorCoinBaseEatCallback size mismatch");

/*
ActorCoinBase::createModel()
ActorCoinBase::blockHitInit()
ActorCoinBase::setBaseMaxSpeed()
ActorCoinBase::setObjBgFoot(bool)
ActorCoinBase::setObjBgCallBack()
ActorCoinBase::objbgHeadCallBack(ObjBgBase*, BgCollision*)
ActorCoinBase::releaseCoinObjBg()
ActorCoinBase::setSandEffect()
ActorCoinBase::checkAirWaterIn()
ActorCoinBase::bgOffsetUpLineCheck()
ActorCoinBase::changeBgCheckStatus()
ActorCoinBase::checkWaterCoin(float*)
ActorCoinBase::checkBgFootSpeedCalc()
ActorCoinBase::setFlashInTimer()
ActorCoinBase::setEatNiceCoin()
ActorCoinBase::setEatAreaNiceCoin()

ActorCoinBase::cToranpolinJumpYSpeed
ActorCoinBase::cDrawOffsetYpos
ActorCoinBase::cCreateOffsetYpos
ActorCoinBase::cBaseGravity
ActorCoinBase::cBaseMaxXSpeed
ActorCoinBase::cBaseMaxYSpeed
ActorCoinBase::cWaterGravity
ActorCoinBase::cWaterYmaxSpeed
ActorCoinBase::cDemoXSpeedMax
ActorCoinBase::cDemoYSpeedMax
ActorCoinBase::cDemoJumpSpeed
ActorCoinBase::cDemoJumpGravity
ActorCoinBase::cJumpDownFootXspeed
ActorCoinBase::cJumpDownFootGravity
ActorCoinBase::cBoundUpSpeed
*/

// vtbl Address: 0x100F1AF0
class ActorCoinBase : public ChangeBlockCoin
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA3B4
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA3B8
    SEAD_RTTI_OVERRIDE(ActorCoinBase, ChangeBlockCoin)

public:
    // Address: 0x026BF78C
    ActorCoinBase(const ActorCreateParameter& param);
    // Address: 0x026C1DE8
    ~ActorCoinBase() override { }

protected:
    // Address: 0x026BF9D0
    bool execute() override;
    // Address: 0x026BFB9C
    bool draw() override;

public:
    // Address: 0x026BFDC4
    void waterSplashEffect(const sead::Vector3f& pos) override;
    // Address: 0x026BFE20
    void yoganSplashEffect(const sead::Vector3f& pos) override;
    // Address: 0x026BFE84
    void yoganWaveSplashEffect(const sead::Vector3f& pos) override;
    // Address: 0x026BFEE8
    void poisonSplashEffect(const sead::Vector3f& pos) override;
    
    // Address: 0x026BFD18
    void beginFunsui() override;
    // Address: 0x026BFD30
    void endFunsui(f32 speed_y) override;
    // Address: 0x026C1C00
    bool isFunsui() const override;

    // Address: 0x026C1BF4
    bool isReactQuake() const override
    {
        return true;
    }

    // Address: 0x026BFC58
    void reactQuake(QuakeType type) override;

    // Address: 0x026BFC40
    u32 checkModelCoin() override;

    // Address: 0x026C02D0
    bool boundCollisionCheck();
    // Address: 0x026BF900
    void calcModel();
    // Address: 0x026C0D9C
    void checkDaleteFlash();
    // Address: 0x026C0D1C
    void checktBgInsertDelete();
    // Address: 0x026C0104
    void createModel();
    // Address: 0x026C0070
    void createParentTypeSet();
    // Address: 0x026C0ABC
    u32 dropBgCheck(unsigned char, unsigned char, float);
    // Address: 0x026BFF4C
    void initial();
    // Address: 0x026C01F0
    void setAngleY();
    // Address: 0x026C0364
    void setBgCheckOutBg();
    // Address: 0x026C0244
    void setCollisionFootSet(sead::BitFlag<u8>);
    // Address: 0x026BFD40
    void setCullSizeNormal();
    // Address: 0x026C05F0
    void setEffectAirWater(BgCollision::AirWaterFaceInfo& air_water_face_info);
    // Address: 0x026C0E24
    void setObjBgCenter(bool register_collider);
    // Address: 0x026C04E4
    void setPowDownBgCheckWall();
    // Address: 0x026C0560
    void setWaterAngle();
    // Address: 0x026C0F54
    void setWaterSpeed();

    // Address: 0x026C1C08
    virtual u32 isCoinExecCullCheck()
    {
        return 1;
    }
    // Address: 0x026BFD40
    virtual void setEatYoshiStatus();

    // StateID_PowDown          Address: 0x1021F0E8
    // initializeState_PowDown  Address: 0x026C0F7C
    // executeState_PowDown     Address: 0x026C1084
    // finalizeState_PowDown    Address: 0x026C1DCC
    DECLARE_STATE_VIRTUAL_ID_BASE(ActorCoinBase, PowDown);
    // StateID_FreeDown         Address: 0x1021F10C
    // initializeState_FreeDown Address: 0x026C11F8
    // executeState_FreeDown    Address: 0x026C1300
    // finalizeState_FreeDown   Address: 0x026C1DD0
    DECLARE_STATE_VIRTUAL_ID_BASE(ActorCoinBase, FreeDown);

    // StateID_EatIn            Address: 0x1021F09C
    // initializeState_EatIn    Address: 0x026C1DD4
    // executeState_EatIn       Address: 0x026C1510
    // finalizeState_EatIn      Address: 0x026C1DD8
    DECLARE_STATE_ID(ActorCoinBase, EatIn);
    // StateID_EatNow           Address: 0x1021F0BC
    // initializeState_EatNow   Address: 0x026C1DDC
    // executeState_EatNow      Address: 0x026C1DE0
    // finalizeState_EatNow     Address: 0x026C1DE4
    DECLARE_STATE_ID(ActorCoinBase, EatNow);

public:
    /**
     * @brief 0x00400000 (0.351562500 deg)
     * @par Address: 0x1021F0E4
     */
    static const Angle cWaterAngleAdd;
    /**
     * @brief 0x071c0000 (10 deg)
     * @par Address: 0x1021F0E0
     */
    static const Angle cWaterAngleLimit;

protected:
    AnimModel*      mModel;
    sead::Vector2f  mDrawPosOffset;
    sead::Vector2f  _1cb4;
    f32             _1cbc;
    u32             _1cc0;
    u16             mIsNotTile;
    u32             _1cc8;
    u32             _1ccc;
    u32             _1cd0;
    u32             _1cd4; // zOrderRelated
    u32             _1cd8;
    u8              _1cdc;
    u8              _1cdd;
    u8              _1cde;
    u8              _1cdf;
    u8              _1ce0;
    u8              _1ce1;
    u8              _1ce2;
    u8              _1ce3;
    u8              _1ce4;
    u8              _1ce5;
    u8              _1ce6;
    u8              _1ce7;
    f32             _1ce8;
    f32             _1cec;
    u8              _1cf0;
    ActorCoinBaseEatCallback mEatCallback;
    u8              _1d1c;
    u8              _1d1d;
    u8              _1d1e;
    u8              _1d1f;
    u8              _1d20;
    u8              _1d21;
    u8              _1d22;
    u8              _1d23;
    f32             _1d24;
    u8              _1d28;
    u8              _1d2c;
};
static_assert(sizeof(ActorCoinBase) == 0x1D30, "ActorCoinBase size mismatch");
