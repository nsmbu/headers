#pragma once

#include <item/ItemBase.h>

/*
ItemUsualMove::cStarJumpSpeed
*/

// vtbl Address: 0x100C0FDC
class ItemUsualMove : public ItemBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA1F4
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EAD38
    SEAD_RTTI_OVERRIDE(ItemUsualMove, ItemBase)

public:
    // Address: 0x0251EBFC
    ItemUsualMove(const ActorCreateParameter& param);
    // Address: 0x0251FE04
    ~ItemUsualMove() override { }

    // Address: 0x0251FDE4
    bool checkGetItem() override;

    // Address: 0x0251FDEC
    virtual void etcTypeInit();
    // Address: 0x0251FDF0
    virtual void etcTypeMove();
    // Address: 0x0251EC6C
    virtual void SlideXSpeedSet();

public:
    // StateID_SlideMove            Address: //!
    // initializeState_SlideMove    Address: //!
    // executeState_SlideMove       Address: //!
    // finalizeState_SlideMove      Address: //!
    DECLARE_STATE_ID(ItemUsualMove, SlideMove)
    // StateID_NoMoveWait           Address: //!
    // initializeState_NoMoveWait   Address: //!
    // executeState_NoMoveWait      Address: //!
    // finalizeState_NoMoveWait     Address: //!
    DECLARE_STATE_ID(ItemUsualMove, NoMoveWait)
    // StateID_StarJump             Address: //!
    // initializeState_StarJump     Address: //!
    // executeState_StarJump        Address: //!
    // finalizeState_StarJump       Address: //!
    DECLARE_STATE_ID(ItemUsualMove, StarJump)
    // StateID_ShootingStar         Address: //!
    // initializeState_ShootingStar Address: //!
    // executeState_ShootingStar    Address: //!
    // finalizeState_ShootingStar   Address: //!
    DECLARE_STATE_ID(ItemUsualMove, ShootingStar)

protected:
    u32 _1a90[(0x1A98 - 0x1A90) / sizeof(u32)];
};
static_assert(sizeof(ItemUsualMove) == 0x1A98, "ItemUsualMove size mismatch");
