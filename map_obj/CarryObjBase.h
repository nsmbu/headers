#pragma once

#include <actor/ActorState.h>
#include <state/MStateVirtualID.h>

class PlayerBase;
class PlayerObject;

/*
//
//      * @brief value
//      * @par Address: 0x
//      */
// TODO:
//     static const u32 cCarryObjGravity;
//     /**
//      * @brief value
//      * @par Address: 0x
//      */
//     static const u32 cCarryObjMaxSpeedY;
//     /**
//      * @brief value
//      * @par Address: 0x
//      */
//     static const u32 cHeadHitBoundSpeedX;
//     /**
//      * @brief value
//      * @par Address: 0x
//      */
//     static const u32 cBlockThrowSpeedX;
//     /**
//      * @brief value
//      * @par Address: 0x
//      */
//     static const u32 cBlockThrowSpeedY;
//     /**
//      * @brief value
//      * @par Address: 0x
//      */
//     static const u32 cBlockSpinThrowSpeedX;
//     /**
//      * @brief value
//      * @par Address: 0x
//      */
//     static const u32 cBlockSpinThrowSpeedY;
//     /**
//      * @brief value
//      * @par Address: 0x
//      */
//     static const u32 cBlockThrowMaxSpeed;
//     /**
//      * @brief value
//      * @par Address: 0x
//      */
//     static const u32 cThrowActorSpeedRate;

// vtbl Address: 0x10106424
class CarryObjBase : public ActorState
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA8CC
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA8D0
    SEAD_RTTI_OVERRIDE(CarryObjBase, ActorState)

public:
    struct FukidashiInfo
    {
        s32            action;
        sead::Vector2f range;
        bool           enable;
    };
    static_assert(sizeof(FukidashiInfo) == 0x10, "CarryObjBase::FukidashiInfo size mismatch");

    // TODO: DoDis
    enum FumiResult
    {
        
    };

public:
    // Address: 0x02721B68
    CarryObjBase(const ActorCreateParameter& param, const FukidashiInfo& fukidashi_info);
    // Address: 0x02722AE4
    ~CarryObjBase() override { }

protected:
    // Address: 0x02721D48
    bool preExecute() override;
    // Address: 0x02721E7C
    void postExecute(MainState state) override;
    // Address: 0x02721F04
    Result destroy() override;
    // Address: 0x027224AC
    void blockHitInit() override;

public:
    // Address: 0x02721E38
    void cancelDisplayFukidashi_(FukidashiInfo* fukidashi_info, s32 player_no);
    // Address: 0x02721DF4
    void displayFukidashi_(FukidashiInfo* fukidashi_info);

    // Address: 0x02721C94
    PlayerBase* getCarriedActor_() const;
    // Address: 0x027221E8
    PlayerObject* getCarriedPlayer_() const;
    // Address: 0x02721F30
    void bgCheck_();
    // Address: 0x02722484
    void turnBound();

    // Address: 0x027228BC
    BgCollision* getBcConstPtr() const override;

    // Address: 0x0272243C
    void setCarryFall(Actor*, s32) override;
    // Address: 0x02722AD0
    bool isSpinLiftUpEnable() const override;
    // Address: 0x0272218C
    void setSpinLiftUpActor(Actor* player) override;

    // Address: 0x02722294
    void setDefaultThrowSpeed_(Actor*);
    // Address: 0x02722230
    void calcCarryPos_();
    // Address: 0x0245987C
    u8 updateCollTimer_();

    // Address: 0x02722ADC
    bool isReactQuake() const override;
    // Address: 0x027224DC
    void reactQuake(QuakeType type) override;

    // Address: Deleted
    virtual void fumiCallback_(Actor*, FumiResult fumi_result);

    // StateID_Wait              Address: 0x10220B9C
    // initializeState_Wait      Address: 0x02721F38
    // executeState_Wait         Address: 0x02721F70
    // finalizeState_Wait        Address: 0x02721FE4
    DECLARE_STATE_VIRTUAL_ID_BASE(CarryObjBase, Wait)
    // StateID_Carry             Address: 0x10220BC0
    // initializeState_Carry     Address: 0x02721FFC
    // executeState_Carry        Address: 0x02722AC8
    // finalizeState_Carry       Address: 0x02722020
    DECLARE_STATE_VIRTUAL_ID_BASE(CarryObjBase, Carry)
    // StateID_Throw             Address: 0x10220BE4
    // initializeState_Throw     Address: 0x027220CC
    // executeState_Throw        Address: 0x02722ACC
    // finalizeState_Throw       Address: 0x027220E4
    DECLARE_STATE_VIRTUAL_ID_BASE(CarryObjBase, Throw)
    // StateID_CarryFall         Address: 0x10220C08
    // initializeState_CarryFall Address: 0x02722124
    // executeState_CarryFall    Address: 0x02722150
    // finalizeState_CarryFall   Address: 0x02722154
    DECLARE_STATE_VIRTUAL_ID_BASE(CarryObjBase, CarryFall)

    // Address: 0x02722338
    virtual void setThrow(Actor*);

    /**
     * @brief When thrown with a spin jump, the actor continuously rotates along the Y-axis.
     * @par Address: 0x02722394
     */
    virtual void chaseThrowAngle();
    
public:
    bool checkCarried() const
    {
        return mFlag & (1 << 2);
    }

    FukidashiInfo getFukidashiInfo() const
    {
        return mFukidashiInfo;
    }

    void setFukidashiInfo(FukidashiInfo fukidashi_info)
    {
        mFukidashiInfo = fukidashi_info;
    }
    
public:
    /**
     * @brief [1, -1]
     * @par Address: 0x10106420
     */
    static const u8 cDirSpeed[2];

protected:
    FukidashiInfo mFukidashiInfo;
    u32           _17d8[(0x17E0 - 0x17D8) / sizeof(u32)];
    u32           mFlag;
    u32           _17E4[(0x17F4 - 0x17E4) / sizeof(u32)];
};
static_assert(sizeof(CarryObjBase) == 0x17F8, "CarryObjBase size mismatch");
