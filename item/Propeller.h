#pragma once

#include <item/ItemUsualMove.h>

/*
Propeller::cSingleDownMaxXSpeed
Propeller::cMultiDownMaxXSpeed
Propeller::cPropellerJumpUpYSpeed
Propeller::cPropellerJumpUpYMaxSpeed
Propeller::cPropellerSpeedMaxUpGravuty
Propeller::cPropellerMaxSpeedY
Propeller::cPropellerGravity

Propeller::initializeState_SingleMove()
Propeller::executeState_SingleMove()
Propeller::finalizeState_SingleMove()
Propeller::create()
Propeller::createModel()
Propeller::initializeSetState()
Propeller::calcModel()
Propeller::execute()
Propeller::levelEffectSet()
Propeller::anmBlockUpOutSet()
Propeller::anmBlockDownOutSet()
Propeller::anmWaitSet()
Propeller::anmFlashWaitSet()
Propeller::anmDropSet()
Propeller::nextNormalMoveStateChange()
Propeller::finishEatOutNextState()
Propeller::checkGetItem()
Propeller::calcSpeedY_()
Propeller::downMoveInit()
Propeller::moveMain()
Propeller::initializeState_ObliquelyJumpMove()
Propeller::finalizeState_ObliquelyJumpMove()
Propeller::executeState_ObliquelyJumpMove()
Propeller::initializeState_BlockAppearMultiJumpUp()
Propeller::finalizeState_BlockAppearMultiJumpUp()
Propeller::executeState_BlockAppearMultiJumpUp()
Propeller::initializeState_BlockAppearMultiJumpDown()
Propeller::finalizeState_BlockAppearMultiJumpDown()
Propeller::executeState_BlockAppearMultiJumpDown()
Propeller::initializeState_DropMove()
Propeller::finalizeState_DropMove()
Propeller::executeState_DropMove()
Propeller::initializeState_CreateUpJump()
Propeller::finalizeState_CreateUpJump()
Propeller::executeState_CreateUpJump()
Propeller::initializeState_EatOut()
Propeller::finalizeState_EatOut()
Propeller::executeState_EatOut()
*/

// vtbl Address: 0x100C2CD8
class Propeller : public ItemUsualMove
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EAEE0
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EAEE4
    SEAD_RTTI_OVERRIDE(Propeller, ItemUsualMove)

public:
    // Address: 0x0252431C
    Propeller(const ActorCreateParameter& param);
    // Address: 0x02526570
    ~Propeller() override { }

protected:
    u32 _1a98[(0x1AC0 - 0x1A98) / sizeof(u32)];
};
static_assert(sizeof(Propeller) == 0x1AC0, "Propeller size mismatch");
