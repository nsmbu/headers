#pragma once

#include <collision/RectangleObjBg.h>
#include <map_obj/CarryObjBase.h>

// vtbl Address: 0x10105988
class CarryBlockBase : public CarryObjBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA8D4
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA8D8
    SEAD_RTTI_OVERRIDE(CarryBlockBase, CarryObjBase)

public:
    // Address: 0x0271DB3C
    CarryBlockBase(const ActorCreateParameter& param, RectangleObjBg& bg_collision, FukidashiType fukidashi_type);
    // Address: 0x0271F260
    ~CarryBlockBase() override { }

protected:
    // Address: 0x0271DC5C
    bool preExecute() override;
    // Address: 0x0271DCB4
    bool execute() override;
    // Address: 0x02721E7C
    void postExecute(MainState state) override;
    // Address: 0x0271F244
    void lastExecute() override;

public:
    // Address: 0x0271F010
    BgCollision* getBcConstPtr() const override;

    // Address: 0x0271E884
    void setCarryFall(Actor*, s32) override;
    // Address: 0x0271F0B0
    bool isSpinLiftUpEnable() const override;
    // Address: 0x0271E6DC
    void setSpinLiftUpActor(Actor* player) override;

    // StateID_Carry             Address: 0x10220A94
    // initializeState_Carry     Address: 0x0271EB14
    // executeState_Carry        Address: 0x0271EB60
    // finalizeState_Carry       Address: 0x0271EBF0
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(CarryObjBase, Carry)
    // StateID_Throw             Address: 0x10220A70
    // initializeState_Throw     Address: 0x0271E970
    // executeState_Throw        Address: 0x0271E9AC
    // finalizeState_Throw       Address: 0x0271EAE0
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(CarryObjBase, Throw)
    // StateID_CarryFall         Address: 0x10220AB8
    // initializeState_CarryFall Address: 0x0271EC3C
    // executeState_CarryFall    Address: 0x0271EC74
    // finalizeState_CarryFall   Address: 0x0271EC78
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(CarryObjBase, CarryFall)

    // Address: 0x0271E744
    void setThrow(Actor*) override;

    // Address: 0x0271E890
    bool checkFootBound_();
    // Address: 0x0271E590
    bool isRidePlayerBgCross_(Dir);
    // Address: 0x0271E7E4
    void offThrowStatus_();
    // Address: 0x0271E750
    void onThrowStatus_();
    // Address: 0x0271E398
    void setRandomBound_();
    // Address: 0x0271DBE8
    void updateObjBgCollTimer_();

    // Address: 0x0271DD58
    static void objbgCallbackFoot(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x0271DF50
    static void objbgCallbackHead(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x0271E148
    static void objbgCallbackWall(ObjBgBase* ob_self, BgCollision* bc_other, Dir direction);
    
    // Address: 0x0271F240
    virtual void executeMain_()
    {
    }
    // Address: 0x0271F254
    virtual void calcModel_()
    {
    }
    
    // Address: 0x0271E37C
    virtual void objbgCallbackPlayerFoot(Actor*);
    // Address: 0x0271E380
    virtual void objbgCallbackYoshiFoot(Actor*);
    // Address: 0x0271E390
    virtual void objbgCallbackEnemyFoot(Actor*);
    // Address: 0x0271E394
    virtual void objbgCallbackEtcFoot(Actor*);
    // Address: 0x0271E404
    virtual void objbgCallbackPlayerHead(Actor*);
    // Address: 0x0271E4C0
    virtual void objbgCallbackYoshiHead(Actor*);
    // Address: 0x0271E4D0
    virtual void objbgCallbackEnemyHead(Actor*);
    // Address: 0x0271E4D4
    virtual void objbgCallbackEtcHead(Actor*);
    // Address: 0x0271E4D8
    virtual void objbgCallbackPlayerWall(Actor*, Dir);
    // Address: 0x0271E578
    virtual void objbgCallbackYoshiWall(Actor*, Dir);
    // Address: 0x0271E588
    virtual void objbgCallbackEnemyWall(Actor*, Dir);
    // Address: 0x0271E58C
    virtual void objbgCallbackEtcWall(Actor*, Dir);
    // Address: 0x0271F258
    virtual u32 objbgCallbackBreak(BgCollision*);
    // Address: Deleted
    virtual void ccCallbackEnemy(Collision*, Collision*);

protected:
    RectangleObjBg*      mObjBg;
    s32                  _17fc;
};
static_assert(sizeof(CarryBlockBase) == 0x1800, "CarryBlockBase size mismatch");
