#pragma once

#include <actor/ActorState.h>
#include <collision/LineObjBg.h>
#include <graphics/AnimModel.h>
#include <state/MStateVirtualID.h>

/**
 * @brief Base class for Chikuwa (Donut) blocks.
 * @details Used by both the Donut Block and the Kamek Floor Block.
 * @note Does not override RTTI.
 * @par @c vtable Address: 0x1010A30C
 */
class ChikuwaBlockBase : public ActorMultiState
{
public:
    // Address: 0x02747DE4
    ChikuwaBlockBase(const ActorCreateParameter& param);
    // Address: 0x02748EC4
    ~ChikuwaBlockBase() override { };

protected:
    // Address: 0x02747F84
    bool draw() override;

public:
    // Address: 0x02748E54
    virtual void writeUnitNextMove_()
    {
    }
    // Address: 0x02748E58
    virtual void setReturnLineObjBg_()
    {
    }

    // StateID_Wait         Address: 0x102216C8
    // initializeState_Wait Address: 0x027484F0
    // executeState_Wait    Address: 0x02748504
    // finalizeState_Wait   Address: 0x02748E5C
    DECLARE_STATE_VIRTUAL_ID_BASE(ChikuwaBlockBase, Wait)
    // StateID_DownMove         Address: 0x102216EC
    // initializeState_DownMove Address: 0x02748630
    // executeState_DownMove    Address: 0x02748640
    // finalizeState_DownMove   Address: 0x02748E60
    DECLARE_STATE_VIRTUAL_ID_BASE(ChikuwaBlockBase, DownMove)
    // StateID_PosCreateSet         Address: 0x10221710
    // initializeState_PosCreateSet Address: 0x027486E8
    // executeState_PosCreateSet    Address: 0x027486F4
    // finalizeState_PosCreateSet   Address: 0x02748E64
    DECLARE_STATE_VIRTUAL_ID_BASE(ChikuwaBlockBase, PosCreateSet)
    // StateID_AgainZoomUp         Address: 0x10221734
    // initializeState_AgainZoomUp Address: 0x02748E68
    // executeState_AgainZoomUp    Address: 0x02748784
    // finalizeState_AgainZoomUp   Address: 0x02748E6C
    DECLARE_STATE_VIRTUAL_ID_BASE(ChikuwaBlockBase, AgainZoomUp)

    // Address: 0x027480C0
    void createModel();
    // Address: 0x0274849C
    void baseInitial();
    // Address: 0x02748204
    void calcModel(f32 offsetY);
    // Address: 0x0274830C
    void clrPlayerRideFlag();
    // Address: 0x02748354
    bool checkLineRide();

    // Address: 0x02747FB4
    static void lineFootCallBack(ObjBgBase* ob_self, BgCollision* bc_other);

protected:
    LineObjBg<1> mCollider;
    AnimModel* mModel;
    TexturePatternAnimation* mTexAnim;
    s8 mSteppingPlayerIDs[4];
    sead::Vector3f mSpawnPos;
    u32 mShakeXOffset;
    u32 mShakeAngleZ;
    u32 mStepHoldCounter;
    u32 mShakeDelayTimer;
    u16 mFallDelayTimer;
    f32 mRespawnScale;
    u16 mRespawnDelayTimer;
    bool mBgRestored;
    bool mYoshiStepping;
    u8 _19c4[4];
};
static_assert(sizeof(ChikuwaBlockBase) == 0x19C8, "ChikuwaBlockBase size mismatch");
