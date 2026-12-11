#pragma once

#include <enemy/Enemy.h>
#include <player/PlayerObject.h>

class PlayerBase;
class PlayerObject;

/*
void updateNoHitPlayerCarryActor_();
*/

// vtbl Address: 0x100625BC
class CarryEnemyBase : public Enemy
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9F7C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9FC0
    SEAD_RTTI_OVERRIDE(CarryEnemyBase, Enemy)

public:
    // Address: 0x022EB09C
    CarryEnemyBase(const ActorCreateParameter& param);

    // Address: 0x022EB18C
    bool preExecute() override;
    // Address: 0x022EB218
    Result destroy() override;

    bool isSpinLiftUpEnable() const override
    {
        return isState(StateID_Sleep);
    }

    // Address: 0x022EB368
    void setSpinLiftUpActor(Actor* player) override;

    // Address: 0x022EBC60
    void normalVsPlHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022EC130
    bool hitCallbackIce(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022EC18C
    bool hitCallbackShell(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022EC59C
    bool hitCallbackShadowkun(bool& dead, Collision* cc_self, Collision* cc_other) override;

protected:
    // Address: 0x022EBD7C
    virtual void fumiCallbackNormal_(Actor* player);
    // Address: 0x022EBD80
    virtual void fumiCallbackMame_(Actor* player);
    // Address: 0x022EBD84
    virtual void fumiCallbackSpin_(Actor* player);

    // Address: 0x022EBE7C
    virtual void plHitCheckNormal_(Collision* cc_self, Collision* cc_other);
    // Address: 0x022EBD88
    bool fumiCheckNormal_(Collision* cc_self, Collision* cc_other);

    // Address: 0x022EBFEC
    virtual void plHitCheckSleep_(Collision* cc_self, Collision* cc_other);
    // Address: 0x022EBED8
    bool fumiCheckSleep_(Collision* cc_self, Collision* cc_other);

    // Address: 0x022EC06C
    virtual void plHitCheckCarry_(Collision* cc_self, Collision* cc_other);
    // Address: 0x022EC068
    bool fumiCheckCarry_(Collision* cc_self, Collision* cc_other);

    // Address: 0x022ED6FC
    virtual void setKick_(Collision* cc_self, Collision* cc_other);

    virtual void setCarryReleaseActionDrop_(const Actor* player) = 0;
    virtual void setCarryReleaseActionThrow_(const Actor* player, bool hard) = 0;

public:
    // StateID_CarryMove            Address: 0x101FF7EC
    // initializeState_CarryMove    Address: 0x022ECD00
    // executeState_CarryMove       Address: 0x022ECD8C
    // finalizeState_CarryMove      Address: 0x022ECF84
    DECLARE_STATE_VIRTUAL_ID_BASE(CarryEnemyBase, CarryMove)
    // StateID_Sleep                Address: 0x101FF810
    // initializeState_Sleep        Address: 0x022ED700
    // executeState_Sleep           Address: 0x022ED704
    // finalizeState_Sleep          Address: 0x022ED708
    DECLARE_STATE_VIRTUAL_ID_BASE(CarryEnemyBase, Sleep)
    // StateID_Throw                Address: 0x101FF834
    // initializeState_Throw        Address: 0x022ED02C
    // executeState_Throw           Address: 0x022ED70C
    // finalizeState_Throw          Address: 0x022ED07C
    DECLARE_STATE_VIRTUAL_ID_BASE(CarryEnemyBase, Throw)

    // Address: 0x022EB844
    Actor* getCarryActor() const;
    // Address: Deleted
    Actor* getCarryActorPtr() const;

    // Address: 0x022EB808
    PlayerObject* getCarryPlayer() const;
    // Address: 0x022EB190
    PlayerObject* getCarryPlayerPtr() const;

    // Address: 0x022EB370
    bool putThrowInWallCheck(const Actor* player);
    // Address: 0x022EB724
    void setDeathInfoCarryBgIn(const Actor* player, bool eff_set);

    // Address: 0x022EBA94
    void onCcThrowStatus();
    // Address: 0x022EBADC
    void onBcGetCoinStatus();

    // Address: 0x022EBB64
    void offCcThrowStatus();
    // Address: 0x022EBBAC
    void offBcGetCoinStatus();

protected:
    // Address: 0x022EB1CC
    void callPlayerCancelCarryAction_();

    // Address: 0x022EB888
    bool checkSideCarry_(Actor* player);
    // Address: 0x022EB880
    void setSideCarryActor_(Actor* player);
    // Address: 0x022EB23C
    void setCarryActorImpl_(const Actor* player, PlayerObject::LiftUpOption type);

    // Address: 0x022EBB2C
    void initializeThrowCommon_();
    // Address: 0x022EBBFC
    void finalizeThrowCommon_();

    // Address: 0x022EC648
    void setKickInfoCommon_(const Actor* player);
    void setKickInfo_(const Actor* player, u16 no_hit_time, const StateID& state_id)
    {
        setKickInfoCommon_(player);
        mPlayerNoHitTimer.reset(mPlayerNo, no_hit_time);
        changeState(state_id);
    }

    // Address: 0x022EBC34
    Dir getHitDirLR_(Collision* cc_self, Collision* cc_other);

    // Address: 0x022EB988
    bool checkEnableRecoverFromSleep_() const;

    // Address: 0x022EC6B8
    void getEnemyCarryPos_(sead::Vector3f* pos, const PlayerObject& player) const;
    // Address: 0x022ECA60
    void adjustCarryCollisionShape_(Collision* cc, const PlayerObject& player) const;

    bool isModeCarry() const
    {
        return isState(StateID_CarryMove);
    }

    bool isModeSleep() const
    {
        return isState(StateID_Sleep);
    }

protected:
    sead::Vector3f              mCarryBaseOffset;
    Collision::Xy               mPreCarryCcCenterOffset;
    Collision::Xy               mPreCarryCcRadius;
    f32                         mCarryChangePosZ;
    u32                         _18a0;                      ///< Unused.
    u32                         _18a4;                      ///< Unused.
    s8                          mCarryPlayerNo;
    UniqueID                    mCarryPlayerID;
    bool                        mForceSetShellDamageEffect;
    bool                        mIsLiftUp;
};
static_assert(sizeof(CarryEnemyBase) == 0x18B8, "CarryEnemyBase size mismatch");
