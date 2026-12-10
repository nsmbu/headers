#pragma once

#include <actor/ActorState.h>
#include <actor/ScoreMgr.h>
#include <collision/RectangleObjBg.h>
#include <state/MStateVirtualID.h>

// This is the global enum for all possible contents for blocks
enum BlockInItem
{
    cBlockInItem_FireMushroom = 0,     ///< Super Mushroom if small, Fire Flower otherwise.
    cBlockInItem_MiniMushroom,         ///< Always a Mini Mushroom.
    cBlockInItem_LifeMushroom,         ///< Always a 1-Up Mushroom.
    cBlockInItem_Mushroom,             ///< Always a Super Mushroom.
    cBlockInItem_FireFlower,           ///< Always a Fire Flower.
    cBlockInItem_IceFlower,            ///< Always an Ice Flower.
    cBlockInItem_PenguinMushroom,      ///< Always a Penguin Suit.
    cBlockInItem_PropellerMushroom,    ///< Always a Propeller Mushroom.
    cBlockInItem_Star,                 ///< Always a Star.
    cBlockInItem_ContinuousStar,       ///< Star if the player already has one, Coin otherwise.
    cBlockInItem_SquirrelMushroom,     ///< Always an Acorn Mushroom.
    cBlockInItem_LifeMoon,             ///< Always a 3-Up Moon.
    cBlockInItem_Coin,                 ///< Always a Coin.
    cBlockInItem_MultiCoin,            ///< Up to 10 coins when hit consecutively.

    cBlockInItem_Vine = 15,            ///< Contains a vine.
    cBlockInItem_Yoshi,                ///< Contains a Yoshi Egg.
    cBlockInItem_Spring,               ///< Contains a Spring.

    cBlockInItem_MushroomIfSmall = 19, ///< Super Mushroom if small, Coin otherwise.

    cBlockInItem_Empty = 21            ///< Contains nothing.
};

// vtbl Address: 0x10101A80
class BlockBase : public ActorMultiState
{
    SEAD_RTTI_OVERRIDE(BlockBase, ActorMultiState)

public:
    /**
     * @brief Defines the current bumping mode. Not to be confused with it's current bump-animation movement direction.
     */
    enum BumpMode : u8
    {
        cBumpMode_None  = 0,
        cBumpMode_Up    = 1,
        cBumpMode_Down  = 2
    };

    enum MoveType
    {
        cMoveType_None  = 0,
        cMoveType_Up    = 1,
        cMoveType_Down  = 2
    };
    static_assert(sizeof(MoveType) == 4);

    /**
     * @brief Defines which face of the block was hit.
     */
    enum HitFace : u8
    {
        cHitFace_None   = 0,
        cHitFace_Bottom = 1,
        cHitFace_Top    = 2,
        cHitFace_Side   = 3
    };
    static_assert(sizeof(HitFace) == 1);

    struct PlayerHit
    {
        u8 _0[4];
        s8 top_player_no;
        s8 bottom_player_no;
        s8 side_player_no;
        u8 _7;
        s8 top_player_no_nslu;
        u8 _9;
        u8 _a;
        u8 _b;
    };
    static_assert(sizeof(PlayerHit) == 0xC, "BlockBase::PlayerHit size mismatch");

public:
    // Address: 0x027044B4
    BlockBase(const ActorCreateParameter& param);
    // Address: 0x02708F48
    virtual ~BlockBase() { }

    // Address: 0x02706D1C
    void commonSingleItemSet(sead::Vector3f& pos, u32, u32, bool spawn_as_child);
    // Address: 0x02706FF4
    void commonMultiItemSet(sead::Vector3f& pos, u32, u32, bool spawn_as_child);

    
    // Address: 0x02707174
    void checkContinueStar(BlockInItem* item, s8 player_no);
    // Address: 0x027049F8
    void checkPlayerCarry(UniqueID);
    // Address: 0x02707BD4
    void checkUpDifferObjBg();
    
    /**
    * @brief General purpose yoshi egg spawning method
    * @par Address: 0x02706BA4
    */
    void checkYoshiEggCreate(bool multi);
    
    // Address: 0x02707334
    void createBlockFlagClear(f32 y_position);
    
    // Address: 0x027062A8
    void createIvy(u8);
    
    /**
    * @brief Spawns a Portable Spring.
    * @par Address: 0x02706430
    */
    void createJumpdai();
    
    // Address: 0x0270674C
    void createMultiItemEgg(Dir direction);
    // Address: 0x027068F4
    void createMultiYoshiEgg(Dir direction, u32);
    // Address: 0x0270655C
    void createSingleYoshiEgg(u32, Dir direction);
    
    // Address: 0x02707474
    void executeBlockFlagClear();
    
    // TODO: Detetmine what the true return types are
    // Address: 0x027078E8
    u32 hitObjBgBreakCheck();
    // Address: 0x027074EC
    u32 hitObjBgCheck();

    // Address: 0x02707B40
    void hopCoinBgcheckSet();
    
    // Address: 0x02707108
    void moveFinishMultiItemSet(sead::Vector3f& pos, u32, u32, bool spawn_as_child);
    // Address: 0x02706F80
    void moveFinishSingleItemSet(sead::Vector3f& pos, u32, u32, bool spawn_as_child);
    
    // Address: 0x027070F8
    void moveStartMultiItemSet(sead::Vector3f& pos, u32, u32, bool spawn_as_child);
    // Address: 0x02706E94
    void moveStartSingleItemSet(sead::Vector3f& pos, u32, u32, bool spawn_as_child);

    // Address: 0x027050F0
    static void objbgBrownBlockFootPlayerCallBack(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x0270595C
    static void objbgBrownBlockHeadPlayerCallBack(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x027060C0
    static void objbgBrownBlockWallPlayerCallBack(ObjBgBase* ob_self, BgCollision* bc_other, Dir direction);

    // Address: 0x02704E88
    static void objbgFootBgCallBack(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x02705528
    static void objbgHeadCallBack(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x02705EFC
    static void objbgWallCallBack(ObjBgBase* ob_self, BgCollision* bc_other, Dir direction);

    // Address: 0x02704BF4
    void objbgEnemyScoreSetCallBack(Actor* enemy);
    // Address: 0x02704ECC
    static void objbgFootActorCallBack(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x02704CB4
    static void objbgFootEnemyCallBack(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x02704AD8
    static void objbgFootPlayerCallBack(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x027052A0
    static void objbgHeadActorCallBack(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x027053DC
    static void objbgWallActorCallBack(ObjBgBase* ob_self, BgCollision* bc_other, Dir direction);
    // Address: 0x02705D8C
    static void objbgWallEnemyCallBack(ObjBgBase* ob_self, BgCollision* bc_other, Dir direction);
    // Address: 0x02705A50
    void objbgWallSetMove(Actor* actor, Dir direction);
    // Address: 0x02705AA4
    void objbgWallShellCallBack(Actor* enemy, ObjBgBase* ob_self, BgCollision* bc_other, Dir direction);

    // Address: 0x02707BC4
    void offHopCoinBgcheckSet();
    // Address: 0x02707BB4
    void onHopCoinBgcheckSet();

    // Address: 0x02708EFC
    virtual void initializeUpMove()
    {
    }

    // Address: 0x02708F00
    virtual void initializeDownMove()
    {
    }

    // Address: 0x02708F04
    virtual void initializeDownMoveDiffer()
    {
    }

    // Address: 0x02708F08
    virtual void blockUpMove()
    {
    }

    /**
     * @brief Used to call it spawnItemUp
     * @par Address: 0x02708F0C
     */
    virtual void blockUpMoveDiffer()
    {
    }

    // Address: 0x02708F10
    virtual void blockDownMove()
    {
    }

    // Address: 0x02708F14
    virtual void blockDownMoveFinish()
    {
    }

    /**
     * @brief Used to call it spawnItemDown
     * @par Address: 0x02708F18
     */
    virtual void blockDownMoveDiffer()
    {
    }

    // Address: 0x02708F1C
    virtual void blockDownMoveDifferFinish()
    {
    }

    // Address: 0x02704868
    virtual void blockScaleSet(u8 direction);

    // Address: 0x02708F20
    virtual u32 checkTenCoinTimer()
    {
        return 0;
    }

    // Address: 0x027048E4
    virtual void commonTenCoinFinishSet();

    /**
     * @brief For NSLU activating the event when struck
     * @par Address: 0x02708F28
     */
    virtual void blockMoveBreakCheck()
    {
    }

    // StateID_UpMove                       Address: 0x1022048C
    // initializeState_UpMove               Address: 0x02707CB4
    // executeState_UpMove                  Address: 0x02707CF0
    // finalizeState_UpMove                 Address: 0x02708F2C
    DECLARE_STATE_VIRTUAL_ID_BASE(BlockBase, UpMove)
    // StateID_DownMoveWait                 Address: 0x102204B0
    // initializeState_DownMoveWait         Address: 0x02707D94
    // executeState_DownMoveWait            Address: 0x02707DA0
    // finalizeState_DownMoveWait           Address: 0x02708F30
    DECLARE_STATE_VIRTUAL_ID_BASE(BlockBase, DownMoveWait)
    // StateID_DownMove                     Address: 0x102204D4
    // initializeState_DownMove             Address: 0x02707DB8
    // executeState_DownMove                Address: 0x02707DFC
    // finalizeState_DownMove               Address: 0x02708F34
    DECLARE_STATE_VIRTUAL_ID_BASE(BlockBase, DownMove)
    // StateID_DownMoveFinish               Address: 0x102204F8
    // initializeState_DownMoveFinish       Address: 0x02707E9C
    // executeState_DownMoveFinish          Address: 0x02707EA8
    // finalizeState_DownMoveFinish         Address: 0x02708F38
    DECLARE_STATE_VIRTUAL_ID_BASE(BlockBase, DownMoveFinish)
    // StateID_UpMoveDiffer                 Address: 0x1022051C
    // initializeState_UpMoveDiffer         Address: 0x02707ED0
    // executeState_UpMoveDiffer            Address: 0x02707F58
    // finalizeState_UpMoveDiffer           Address: 0x02708F3C
    DECLARE_STATE_VIRTUAL_ID_BASE(BlockBase, UpMoveDiffer)
    // StateID_DownMoveDiffer               Address: 0x10220540
    // initializeState_DownMoveDiffer       Address: 0x0270812C
    // executeState_DownMoveDiffer          Address: 0x02708198
    // finalizeState_DownMoveDiffer         Address: 0x02708F40
    DECLARE_STATE_VIRTUAL_ID_BASE(BlockBase, DownMoveDiffer)
    // StateID_DownMoveDifferFinish         Address: 0x10220564
    // initializeState_DownMoveDifferFinish Address: 0x0270828C
    // executeState_DownMoveDifferFinish    Address: 0x02708298
    // finalizeState_DownMoveDifferFinish   Address: 0x02708F44
    DECLARE_STATE_VIRTUAL_ID_BASE(BlockBase, DownMoveDifferFinish)

    void updateObjBgOfs()
    {
        mObjBg.setPointOfs(mBoxBgCollision_Ofs.p0, mBoxBgCollision_Ofs.p1);
    }

    void setObjBgOfs(f32 left, f32 top, f32 right, f32 bottom)
    {
        mBoxBgCollision_Ofs.p0.set(left, top);
        mBoxBgCollision_Ofs.p1.set(right, bottom);
        updateObjBgOfs();
    }

    void setObjBgOfs(const sead::Vector2f& p0, const sead::Vector2f& p1)
    {
        mBoxBgCollision_Ofs.p0 = p0;
        mBoxBgCollision_Ofs.p1 = p1;
        updateObjBgOfs();
    }

    const RectangleObjBg& getObjBg() const
    {
        return mObjBg;
    }

    u8 getBumpUpTimer() const
    {
        return mBumpUpTimer;
    }

    void setBumpUpTimer(u8 timer)
    {
        mBumpUpTimer = timer;
    }

    BumpMode getBumpMode() const
    {
        return mBumpMode;
    }

    BlockInItem getBaseContent() const
    {
        return mContent;
    }

    Dir getSpawnDirection() const
    {
        return mSpawnDirection;
    }

    MoveType getMoveType() const
    {
        return mMoveType;
    }

protected:
    void executeCommon_();

public:
    /**
     * @brief 0.0546875f
     * @par Address: 0x1010193C
     */
    static const f32 cScaleAdd;
    /**
     * @brief 1.28125f
     * @par Address: 0x10101940
     */
    static const f32 cScaleMax;

    /**
     * @brief [1, 2, 3, 0]
     * @par Address: 0x10101A7C
     */
    static const u8 cWireLineBit[4];

    /**
     * @brief 2.0f
     * @par Address: 0x101019F4
     */
    static const f32 cYspeed;
    /**
     * @brief 0.281f
     * @par Address: 0x101019F8
     */
    static const f32 cYspeedAdd;

protected:
    BgCollisionData     mHeadCollision;
  //u32                             _17d4[4 / sizeof(u32)]; // Alignment???
    RectangleObjBg      mObjBg;
    struct
    {
        sead::Vector2f  p0;
        sead::Vector2f  p1;
    }                   mBoxBgCollision_Ofs;
    f32                 mInitialY;
    f32                 mBumpOffsetY;
    f32                 mBumpScaleMin;
    f32                 mBumpScaleStep;
    f32                 mBumpScaleMax;
    f32                 mBumpAccelY;
    u32                 mBumpReturnTimer;
    u32                 _1a94;
    Dir             mDestroyHitDirection;
    u32                 _1a9c;
    u16                 _1aa0;
    u16                 _1aa2;
    u16                 _1aa4;
    u8                  _1aa6;
    u8                  _1aa7;
    s8                  mSideHitPlayerNo;
    s8                  _1aa9;
    u8                  _1aaa;
    u8                  mBumpUpTimer;
    bool                mSideHitBumping;
    HitFace             mHitFace;
    BumpMode            mBumpMode;
    u8                  _1aaf;
    u8                  _1ab0;
    u8                  _1ab1;   // Dir
    u8                  mPlayerNo2;
    u8                  _1ab3;
    u32                 _1ab4;
    BlockInItem         mContent;
    s32                 mHitPlayerNo;
    Dir             mSpawnDirection;
    u8                  mForceUpwardSpawn;
    u32                 _1ac8;
    bool                mBlockHitNotBoundable;
    u8                  _1acd;
    bool                mSpawnContentAsChild;
    bool                mNoAddScoreOnDestroy;
    MoveType            mMoveType;
    f32                 mDeltaX;
    f32                 mDeltaY;
    u32                 _1adc;
    u32                 _1ae0;
    ScoreMgr::ScoreType mScore;
    u32                 _1ae8;
    u32                 _1aec;
    sead::SafeArray<PlayerHit, cPlayerNum> mPlayerHit;
    bool                mBumpCoinSpawned;
    u32                 mCoinSpawnCooldown;
};
static_assert(sizeof(BlockBase) == 0x1B28, "BlockBase size mismatch");
