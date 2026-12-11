#pragma once

#include <map_obj/ActorCoinBase.h>

// TODO: states, methods.

// vtbl Address: 0x100F74A4
class ActorCoinShowerJump : public ActorCoinBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EB0EC
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EB120
    SEAD_RTTI_OVERRIDE(ActorCoinShowerJump, ActorCoinBase);

public:
    // Address: 0x026D586C
    ActorCoinShowerJump(const ActorCreateParameter& param);
    // Address: 0x026D6590
    ~ActorCoinShowerJump() override { }

protected:
    // Address: 0x026D58E8
    Result create() override;

public:
    // Address: 0x026D6388
    void reactQuake(QuakeType type) override;

    // Address: 0x026D5A50
    void noHitCheck();
    // Address: 0x026D5A78
    void setBoundFinishXSpeed();

public:
    // StateID_JumpDownMove         Address: 0x1021F5F8
    // initializeState_JumpDownMove Address: 0x026D5D8C
    // executeState_JumpDownMove    Address: 0x026D5F3C
    // finalizeState_JumpDownMove   Address: 0x026D658C
    DECLARE_STATE_ID(ActorCoinShowerJump, JumpDownMove)
    // StateID_JumpUpMove           Address: 0x1021F5D8
    // initializeState_JumpUpMove   Address: 0x026D5AE4
    // executeState_JumpUpMove      Address: 0x026D5CDC
    // finalizeState_JumpUpMove     Address: 0x026D6588
    DECLARE_STATE_ID(ActorCoinShowerJump, JumpUpMove)

protected:
    f32 _1d30;
    u16 _1d34;
    u16 _1d36;
};
static_assert(sizeof(ActorCoinShowerJump) == 0x1D38, "ActorCoinShowerJump size mismatch");
