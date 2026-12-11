#pragma once

#include <collision/RectangleObjBg.h>
#include <collision/DrcTouchCallBack.h>
#include <graphics/AnimModel.h>
#include <enemy/EnemyBoyonMgr.h>
#include <enemy/Enemy.h>

// vtbl Address: 0x100A6D94
class BlockBoyonMgr : public EnemyBoyonMgr
{
public:
    BlockBoyonMgr()
        : EnemyBoyonMgr(nullptr)
    { }

    // Address: 0x0245E5C0
    sead::Vector3f getParentScale() override;

    void getParentScale(const sead::Vector3f* scale)
    {
        mParentScale = scale;
    }

protected:
    const sead::Vector3f* mParentScale;
};

/*
BlockEl::createMdl(int)
BlockEl::calcMdl_(sead::Vector3<float> const&)
BlockEl::removeMdl(int)
BlockEl::playanm(int)
BlockEl::setClrAnim(char*, int)
BlockEl::calcMdl(sead::Vector3<float> const&)
BlockEl::callBackH(ObjBgBase*, BgCollision*)
BlockEl::callBackW(ObjBgBase*, BgCollision*, Dir)
BlockEl::checkPressFoot_(Actor*, Actor*)
BlockEl::checkPressHead_(Actor*, Actor*)
BlockEl::checkPressWall_(Actor*, Actor*, Dir)
BlockEl::calcBgc()
BlockEl::calcSpeedY_()
BlockEl::isBgcEntry()
BlockEl::collapseMove(signed char*)
BlockEl::boyonBegin()
*/

// vtbl Address: 0x100A6F4C
class BlockEl : public RectangleObjBg
{
public:
    BlockEl()
        : RectangleObjBg()
        , mParent(nullptr)
        , _2d4(0)
        , mBoyonMgr()
    { }

    // Address: 0x0245E5E0
    ~BlockEl() override;

    AnimModel* getModel() const
    {
        return mModel;
    }

    u32 getPathIdx() const
    {
        return mPathIdx;
    }

    const sead::Vector3f& getWorldPos() const
    {
        return mWorldPos;
    }

    // Address: 0x0245A074
    void initialize(Actor* parent, const sead::Vector3f& pos, s32 snake_type);

    // Address: 0x0245A2D0
    void draw();

public:
    // Address: 0x024598AC
    static void callBackF(ObjBgBase* bg_self, BgCollision* cc_other);

protected:
    u32 mPieceIdx;
    u32 _294;
    AnimModel* mModel;
    sead::Vector3f mWorldPos;
    sead::Vector3f _2a8;
    sead::Vector3f _2b4;
    sead::Vector3f _2c0;
    u32 mPathIdx;
    Actor* mParent;
    u16 _2d4;
    sead::Vector3f mModelScale;
    BlockBoyonMgr mBoyonMgr;
    u32 _308;
    u32 _30c;
};
static_assert(sizeof(BlockEl) == 0x310, "BlockEl size mismatch");

/*
LeadBlock::move(signed char*)
LeadBlock::shift(signed char*)
*/

// vtbl Address: 0x100A6F4C
class LeadBlock : public BlockEl
{
public:
    // Address: 0x0245E658
    ~LeadBlock() override;

protected:
    u32 _310;
    u32 _314;
};
static_assert(sizeof(LeadBlock) == 0x318, "SnakeBlock::LeadBlock size mismatch");

/*
SnakeBlock::allocate()
SnakeBlock::initBlock()
SnakeBlock::setTerminalState()

SnakeBlock::playanm()
SnakeBlock::calcBasePos()
SnakeBlock::calcBlockBgc()
SnakeBlock::calcMdl()

SnakeBlock::createBlockMdl()
SnakeBlock::makeRoot()
SnakeBlock::removeBlock()
SnakeBlock::blockShift()
SnakeBlock::collapseCullCheck()
SnakeBlock::collapseCullCheck2()
SnakeBlock::isOnSnakeAnyPlayer()
SnakeBlock::isOnSnakeAllPlayer()
SnakeBlock::playShiftSE()
SnakeBlock::resetOldPos()
SnakeBlock::setDrcTouchActorDeath(sead::Vector2<float> const&)
*/

// vtbl Address: 0x100A717C
class SnakeBlock : public Enemy
{
    // No RTTI override

public:
    enum SnakeType
    {
        cSnakeType_Normal,
        cSnakeType_Icy
    };

    enum StartCondition
    {
        cStartCondition_SinglePlayer,
        cStartCondition_AlwaysActive,
        cStartCondition_AllPlayers
    };

public:
    // vtbl Address: 0x100A7124
    class SnakeBlockDrcTouchCallBack : public DrcTouchCallBack
    {
    public:
        // Address: 0x0245CF04
        bool startTouchObjBg(ObjBgBase* bg_collision, const sead::Vector2f& pos) override;
        // Address: 0x0245D018
        void startTouchObjBgSe(ObjBgBase* bg_collision, const sead::Vector2f& pos) override;
    };
    static_assert(sizeof(SnakeBlockDrcTouchCallBack) == 0x4, "SnakeBlock::SnakeBlockDrcTouchCallBack size mismatch");

public:
    SnakeBlock(const ActorCreateParameter& param)
        : Enemy(param)
        , mLeadBlock()
        , mMiddleBlock()
        , mPathDirection(nullptr)
        , mPathLen(0)
        , _5c04(0)
        , mRepeatMovement(false)
        , mRepeatRailNode(0)
        , _5c28()
        , mDrcTouchCallback()
    { }

    // Address: 0x0245E6F0
    ~SnakeBlock() override { };

    // Address: 0x0245B164
    Result create() override;
    // Address: 0x0245B6A0
    bool execute() override;
    // Address: 0x0245B77C
    bool draw() override;
    // Address: 0x0245B7F8
    Result destroy() override;

    // Address: Deleted
    virtual void deleteReady();

    // Address: 0x0245CE3C
    virtual bool checkCulling();

public:
    const LeadBlock& getLeadBlock(u32 idx) const
    {
        return mLeadBlock[idx];
    }

    const BlockEl& getMiddleBlock(u32 idx) const
    {
        return mMiddleBlock[idx];
    }

    // StateID_Wait                       Address: 0x1020740C
    // initializeState_Wait               Address: 0x0245B818
    // executeState_Wait                  Address: 0x0245B940
    // finalizeState_Wait                 Address: 0x0245E7A8
    DECLARE_STATE_ID(SnakeBlock, Wait)
    // StateID_Move                       Address: 0x1020742C
    // initializeState_Move               Address: 0x0245BBB0
    // executeState_Move                  Address: 0x0245BD54
    // finalizeState_Move                 Address: 0x0245E7AC
    DECLARE_STATE_ID(SnakeBlock, Move)

    // StateID_Shake         Address: 0x1020744C
    // initializeState_Shake Address: 0x0245C094
    // executeState_Shake    Address: 0x0245C188
    // finalizeState_Shake   Address: 0x0245E7B0
    DECLARE_STATE_ID(SnakeBlock, Shake)

    // Fall through first
    // StateID_Collapse1           Address: 0x1020746C
    // initializeState_Collapse1   Address: 0x0245C270
    // executeState_Collapse1      Address: 0x0245C554
    // finalizeState_Collapse1     Address: 0x0245E7B4
    DECLARE_STATE_ID(SnakeBlock, Collapse1)

    // Fall first to last
    // StateID_Collapse2            Address: 0x1020748C
    // initializeState_Collapse2    Address: 0x0245C5F4
    // executeState_Collapse2       Address: 0x0245C678
    // finalizeState_Collapse2      Address: 0x0245E7B8
    DECLARE_STATE_ID(SnakeBlock, Collapse2)

    // Fall all
    // StateID_Collapse3                    Address: 0x102074AC
    // initializeState_Collapse3            Address: 0x0245C848
    // executeState_Collapse3               Address: 0x0245C8C8
    // finalizeState_Collapse3              Address: 0x0245E7BC
    DECLARE_STATE_ID(SnakeBlock, Collapse3)

    // Fall last to first
    // StateID_Collapse4            Address: 0x102074CC
    // initializeState_Collapse4    Address: 0x0245CA68
    // executeState_Collapse4       Address: 0x0245CB40
    // finalizeState_Collapse4      Address: 0x0245E7C0
    DECLARE_STATE_ID(SnakeBlock, Collapse4)

    // StateID_Stop                   Address: 0x102074EC
    // initializeState_Stop           Address: 0x0245CD48
    // executeState_Stop              Address: 0x0245E7C4
    // finalizeState_Stop             Address: 0x0245E7C8
    DECLARE_STATE_ID(SnakeBlock, Stop)

    // StateID_Loop                     Address: 0x1020750C
    // initializeState_Loop             Address: 0x0245E7CC
    // executeState_Loop                Address: 0x0245E7D0
    // finalizeState_Loop               Address: 0x0245E7D4
    DECLARE_STATE_ID(SnakeBlock, Loop)

protected:
    LeadBlock mLeadBlock[2];
    BlockEl mMiddleBlock[20];
    u32 mMiddlePieceCnt;
    f32 mBlockSize;
    u8* mPathDirection;
    u8* mPathMarker;
    u32 mPathLen;
    s16 _5c04;
    const StateID* mEndState;
    SnakeType mSnakeType;
    s32 mFallCascadeTimer;
    u32 mCreateMiddleIdx;
    StartCondition mStartCondition;
    bool mRepeatMovement;
    u32 mRepeatRailNode;
    bool mPlayerTouching[cPlayerNum];
    Collision _5c28;
    SnakeBlockDrcTouchCallBack mDrcTouchCallback;
    u32 _5d54;
};
static_assert(sizeof(SnakeBlock) == 0x5D58, "SnakeBlock size mismatch");
