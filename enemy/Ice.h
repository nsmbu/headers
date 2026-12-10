#pragma once

#include <actor/ActorState.h>

class PlayerBase;
class ChibiYoshiBase;

struct IceEffectScale;

// vtbl Address: 0x1005CDF4
class Ice : public ActorState
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9CAC
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9CB0
    SEAD_RTTI_OVERRIDE(Ice, ActorState)

public:
    enum ResultPlAttach { };

    class baseShake
    {
    public:
        virtual void shake(Ice*) const = 0;
    };
    static_assert(sizeof(baseShake) == 0x4, "Ice::baseShake size mismatch");

    // vtbl Address: 0x1007EEA4
    class normalShake : public baseShake
    {
    public:
        // Address: 0x02378898
        void shake(Ice*) const override;
    };
    static_assert(sizeof(normalShake) == sizeof(baseShake));

    // vtbl Address: 0x1007EEB4
    class waterTogeShake : public baseShake
    {
    public:
        // Address: 0x023788C4
        void shake(Ice*) const override;
    };
    static_assert(sizeof(waterTogeShake) == sizeof(baseShake));

public:
    // Address: 0x0236E8F8
    Ice(const ActorCreateParameter& param);

    ~Ice() override = default;

    // Address: 0x0236ED3C
    Result create() override;
    // Address: 0x0236F198
    bool execute() override;
    // Address: 0x0236FCB8
    void lastExecute() override;
    // Address: 0x023700C8
    bool draw() override;
    // Address: 0x023700F0
    Result destroy() override;

    // Address: 0x02370128
    bool isSpinLiftUpEnable() const override;
    // Address: 0x02370280
    void setSpinLiftUpActor(Actor* player) override;

    // Address: 0x02370300
    void waterSplashEffect(const sead::Vector3f& pos) override;
    // Address: 0x02370314
    void yoganSplashEffect(const sead::Vector3f& pos) override;
    // Address: 0x02370328
    void poisonSplashEffect(const sead::Vector3f& pos) override;

    // Address: 0x0237033C
    void blockHitInit() override;

    // Address: 0x023787C8
    bool isReactQuake() const override;
    // Address: 0x02378894
    void reactQuake(QuakeType type) override;

protected:
    // Address: 0x0236ECC8
    void yoganEffect_();

    // Address: 0x0236F35C
    void calcCarryPos_(sead::Vector3f* pos) const;
    // Address: 0x0236F3BC
    void setPosWhenCarry_(const sead::Vector3f& pos);
    // Address: 0x0236F67C
    bool calcBgCheckCarry_();

    // Address: 0x0236EC9C
    void acmIceEffectPos_(sead::Vector2f* pos) const;
    // Address: 0x0236F918
    bool isNeedWaterEffect_() const;
    // Address: Deleted
    void funsuiEffect_();

    // Address: 0x0236F978
    void rotate_(sead::Vector3f* pos, Angle* angle) const;
    // Address: 0x0236FAF0
    void enemyAttach_();
    // Address: 0x0236FBBC
    void calcModel_();

    // Address: 0x02370398
    void initializeSize_(const sead::Vector3f& size);
    // Address: 0x023706D8
    void initializePos_(const sead::Vector3f& size);
    // Address: 0x023708A8
    void initializeWeight_();
    // Address: 0x023723FC
    void initializeCollision_();

    // Address: 0x02372650
    void freezeEffectJust_();
    // Address: 0x023726D8
    void freezeEffect_();

    // Address: 0x02371160
    void comboBreakReq_(Actor* actor, Dir direction);

    // Address: 0x02378608
    bool isQuakeDamage_() const;
    // Address: 0x023787CC
    void quakeDamage_();

    // Address: 0x02373948
    void calcFloatSpeed_();
    // Address: 0x0237330C
    void calcHopSpeedY_();
    // Address: 0x023732C8
    bool calcFunsuiSpeedY_();

    // Address: 0x02370B08
    bool checkPushSink_(const Actor&);

    // Address: 0x023708BC
    void setBc_();
    // Address: 0x02377190
    void setCarryBc_();
    // Address: 0x0236F0F0
    void enlargeBgcLand_();

    // Address: 0x02370464
    float calcLandLine_(const sead::Vector2f&) const;
    // Address: 0x0237051C
    bool calcLandLine_(float*) const;

    // Address: 0x02371268
    static void callBackFoot_(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x02371A84
    static void callBackHead_(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x023720D4
    static void callBackWall_(ObjBgBase* ob_self, BgCollision* bc_other, Dir direction);

    // Address: 0x023731B0
    void setCollisionAttackNormal_(Collision::Attack);

    // Address: 0x02378520
    void meltEffect_();
    // Address: 0x023759AC
    void waterDiveEffect_();

    // Address: 0x02373A30
    void floatWaterSplashEffect_(const sead::Vector2f&, Angle);
    // Address: 0x02373A70
    void floatWaterSplashEffect_(const BgCollision::AirWaterFaceInfo&);
    // Address: 0x023767A4
    void waveYoganEffect_();
    // Address: 0x02376908
    void poisonEffect_();

    // Address: 0x02371754
    u32 createCoin_() const;

    // Address: 0x02370C80
    void playerComboBreakReqCommon_(Actor*, Dir, s32);
    // Address: 0x02370D24
    void treadComboBreakReq_(Actor*, Dir);
    // Address: 0x02370C28
    void breakCantKillEnemy_(Dir);
    // Address: 0x02371E80
    void penguinComboBreakReq_(Actor*, Dir);
    // Address: 0x02371600
    void starBreakReq_(Actor*, Dir);

    // Address: 0x02376A68
    bool scrollOutCheckX_();
    // Address: 0x02376A44
    bool killParent_();
    // Address: 0x02376AA8
    bool scrollOutCheckY_();

    // Address: 0x02371814
    bool checkUnderBreak_(Actor*);
    // Address: 0x02371F50
    bool checkSideBreak_(PlayerBase*);
    // Address: 0x02372018
    bool checkSideBreak_(ChibiYoshiBase*);

    // Address: 0x02370D94
    bool breakBothIce_(Actor*, Dir);

    // Address: 0x0237495C
    bool isDispOver_() const;

    // Address: 0x02370AEC
    static bool acmSelfDirFromTarget_(const Ice& ice, const Actor& actor);

public:
    // StateID_Freeze                   Address: 0x10202780
    // initializeState_Freeze           Address: 0x02372fA0
    // executeState_Freeze              Address: 0x0237300C
    // finalizeState_Freeze             Address: 0x0237A8B8
    DECLARE_STATE_ID(Ice, Freeze)
    // StateID_Cover                    Address: 0x102027A0
    // initializeState_Cover            Address: 0x023730F0
    // executeState_Cover               Address: 0x023730F4
    // finalizeState_Cover              Address: 0x0237A8BC
    DECLARE_STATE_ID(Ice, Cover)
    // StateID_Roll                     Address: 0x102027C0
    // initializeState_Roll             Address: 0x02373158
    // executeState_Roll                Address: 0x02373168
    // finalizeState_Roll               Address: 0x0237A8C0
    DECLARE_STATE_ID(Ice, Roll)
    // StateID_Hop                      Address: 0x102027E0
    // initializeState_Hop              Address: 0x023731C8
    // executeState_Hop                 Address: 0x02373340
    // finalizeState_Hop                Address: 0x023733c4
    DECLARE_STATE_ID(Ice, Hop)
    // StateID_HopFall                  Address: 0x10202800
    // initializeState_HopFall          Address: 0x0237345C
    // executeState_HopFall             Address: 0x023734C8
    // finalizeState_HopFall            Address: 0x02373548
    DECLARE_STATE_ID(Ice, HopFall)
    // StateID_HopLand                  Address: 0x10202820
    // initializeState_HopLand          Address: 0x023735E0
    // executeState_HopLand             Address: 0x02373720
    // finalizeState_HopLand            Address: 0x023737F0
    DECLARE_STATE_ID(Ice, HopLand)
    // StateID_Sink                     Address: 0x10202840
    // initializeState_Sink             Address: 0x02373830
    // executeState_Sink                Address: 0x02373B0C
    // finalizeState_Sink               Address: 0x02373D0C
    DECLARE_STATE_ID(Ice, Sink)
    // StateID_PushSink                 Address: 0x10202860
    // initializeState_PushSink         Address: 0x02373D68
    // executeState_PushSink            Address: 0x02373E30
    // finalizeState_PushSink           Address: 0x02374138
    DECLARE_STATE_ID(Ice, PushSink)
    // StateID_Float                    Address: 0x10202880
    // initializeState_Float            Address: 0x02374194
    // executeState_Float               Address: 0x02374290
    // finalizeState_Float              Address: 0x0237448C
    DECLARE_STATE_ID(Ice, Float)
    // StateID_SmallFloat               Address: 0x102028A0
    // initializeState_SmallFloat       Address: 0x023744E8
    // executeState_SmallFloat          Address: 0x02374578
    // finalizeState_SmallFloat         Address: 0x02374800
    DECLARE_STATE_ID(Ice, SmallFloat)
    // StateID_FloatWait                Address: 0x102028C0
    // initializeState_FloatWait        Address: 0x0237485C
    // executeState_FloatWait           Address: 0x02374AF8
    // finalizeState_FloatWait          Address: 0x02374E28
    DECLARE_STATE_ID(Ice, FloatWait)
    // StateID_TogeFloat                Address: 0x102028E0
    // initializeState_TogeFloat        Address: 0x02374E84
    // executeState_TogeFloat           Address: 0x02374F80
    // finalizeState_TogeFloat          Address: 0x023751C0
    DECLARE_STATE_ID(Ice, TogeFloat)
    // StateID_ShakeFloat               Address: 0x10202900
    // initializeState_ShakeFloat       Address: 0x0237521C
    // executeState_ShakeFloat          Address: 0x02375280
    // finalizeState_ShakeFloat         Address: 0x02375494
    DECLARE_STATE_ID(Ice, ShakeFloat)
    // StateID_Air                      Address: 0x10202920
    // initializeState_Air              Address: 0x023754F0
    // executeState_Air                 Address: 0x023755B4
    // finalizeState_Air                Address: 0x0237575C
    DECLARE_STATE_ID(Ice, Air)
    // StateID_TogeAir                  Address: 0x10202940
    // initializeState_TogeAir          Address: 0x02375798
    // executeState_TogeAir             Address: 0x02375830
    // finalizeState_TogeAir            Address: 0x02375834
    DECLARE_STATE_ID(Ice, TogeAir)
    // StateID_Fall                     Address: 0x10202960
    // initializeState_Fall             Address: 0x02375844
    // executeState_Fall                Address: 0x02375A20
    // finalizeState_Fall               Address: 0x02375EF4
    DECLARE_STATE_ID(Ice, Fall)
    // StateID_Land                     Address: 0x10202980
    // initializeState_Land             Address: 0x02375F34
    // executeState_Land                Address: 0x02376030
    // finalizeState_Land               Address: 0x023762EC
    DECLARE_STATE_ID(Ice, Land)
    // StateID_Dive                     Address: 0x102029A0
    // initializeState_Dive             Address: 0x0237632C
    // executeState_Dive                Address: 0x02376370
    // finalizeState_Dive               Address: 0x023765D4
    DECLARE_STATE_ID(Ice, Dive)
    // StateID_YoganDive                Address: 0x102029C0
    // initializeState_YoganDive        Address: 0x023765D8
    // executeState_YoganDive           Address: 0x023766D8
    // finalizeState_YoganDive          Address: 0x0237A8C4
    DECLARE_STATE_ID(Ice, YoganDive)
    // StateID_WaveYoganDive            Address: 0x102029E0
    // initializeState_WaveYoganDive    Address: 0x02376818
    // executeState_WaveYoganDive       Address: 0x02376900
    // finalizeState_WaveYoganDive      Address: 0x02376904
    DECLARE_STATE_ID(Ice, WaveYoganDive)
    // StateID_PosionDive               Address: 0x10202A00
    // initializeState_PosionDive       Address: 0x0237697C
    // executeState_PosionDive          Address: 0x02376AF0
    // finalizeState_PosionDive         Address: 0x0237A8C8
    DECLARE_STATE_ID(Ice, PosionDive)
    // StateID_FallFromWater            Address: 0x10202A20
    // initializeState_FallFromWater    Address: 0x02376C2C
    // executeState_FallFromWater       Address: 0x02376C60
    // finalizeState_FallFromWater      Address: 0x0237A8CC
    DECLARE_STATE_ID(Ice, FallFromWater)
    // StateID_Carry                    Address: 0x10202A40
    // initializeState_Carry            Address: 0x023772D4
    // executeState_Carry               Address: 0x023773A8
    // finalizeState_Carry              Address: 0x023773DC
    DECLARE_STATE_ID(Ice, Carry)
    // StateID_Throw                    Address: 0x10202A60
    // initializeState_Throw            Address: 0x02377504
    // executeState_Throw               Address: 0x02377728
    // finalizeState_Throw              Address: 0x02377E04
    DECLARE_STATE_ID(Ice, Throw)
    // StateID_Drop                     Address: 0x10202A80
    // initializeState_Drop             Address: 0x02377EA4
    // executeState_Drop                Address: 0x02377F74
    // finalizeState_Drop               Address: 0x0237A8D0
    DECLARE_STATE_ID(Ice, Drop)
    // StateID_MeltNormal               Address: 0x10202AA0
    // initializeState_MeltNormal       Address: 0x023785C8
    // executeState_MeltNormal          Address: 0x0237A8D4
    // finalizeState_MeltNormal         Address: 0x0237A8D8
    DECLARE_STATE_ID(Ice, MeltNormal)
    // StateID_MeltNormalEnd            Address: 0x10202AC0
    // initializeState_MeltNormalEnd    Address: 0x023785FC
    // executeState_MeltNormalEnd       Address: 0x0237A8DC
    // finalizeState_MeltNormalEnd      Address: 0x0237A8E0
    DECLARE_STATE_ID(Ice, MeltNormalEnd)

    // Address: 0x0237271C
    void setInfo(const sead::Vector3f& pos, const IceEffectScale* eff_scale);

    // Address: 0x0236F600
    u8 checkPlAttachHead(Ice::ResultPlAttach*) const;

    // Address: 0x02372800
    void breakReq(Dir direction, s32 player_no);
    // Address: 0x0236F518
    void forceBreakReq(Dir direction, s32 player_no, bool drc_break);
    // Address: 0x0236F4CC
    void releaseObjBg();
    // Address: 0x02372824
    void forceBreakReqInObgBgCallBack(BgCollision* bg_obj, Dir direction, s32 player_no);
    // Address: 0x023716D8
    void floatBreakReq();
    // Address: 0x02370AB4
    bool isBreakReq() const;
    // Address: 0x02372868
    void breakEffect();

    // Address: 0x02372F00
    UniqueID getParentID() const;

    // Address: 0x02372908
    static void ccCallBack(Collision* cc_self, Collision* cc_other);
    // Address: 0x02372E54
    static void ccCallBackWater(Collision* cc_self, Collision* cc_other);

    void breakReq(const Actor& actor)
    {
        breakReq(mPos.x < actor.getPos().x ? cDir_Left : cDir_Right, actor.getPlrNo());
    }

    bool isCarry() const
    {
        return isState(StateID_Carry);
    }

    bool isHop() const
    {
        return isState(StateID_Hop) || isState(StateID_HopFall);
    }
};
