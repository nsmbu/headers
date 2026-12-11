#pragma once

#include <map_obj/ChangeBlockCoin.h>

// vtbl Address: 0x100E6960
class ActorBlockBase : public ChangeBlockCoin
{
    SEAD_RTTI_OVERRIDE(ActorBlockBase, ChangeBlockCoin)

public:
    /**
     * @brief Defines the type of block.
     */
    enum PanelType
    {
        cPanelType_Hatena    = 0, ///< Question Block
        cPanelType_Renga     = 1, ///< Brick Block
        cPanelType_Hit       = 2, ///< Used Block
        cPanelType_Clear     = 3  ///< Invisible Block
    };

    /**
     * @brief Persistent state of the block across area reloads.
     */
    enum ObjBlockInfo
    {
        cObjBlockInfo_Active              = 0,
        cObjBlockInfo_Used                = 1,
        cObjBlockInfo_Destroyed           = 2,
        cObjBlockInfo_TenCoinTimerExpired = 3
    };

public:
    // Address: 0x0269E614
    ActorBlockBase(const ActorCreateParameter& param);
    // Address: 0x026A062C
    ~ActorBlockBase() override { }

protected:
    // Address: 0x0269E6C4
    bool execute() override;
    // Address: 0x0269E77C
    bool draw() override;

public:
    // Address: 0x0269F400
    void initializeDownMoveDiffer() override;
    // Address: 0x0269EBC0
    void blockUpMoveDiffer() override;
    // Address: 0x0269EBC4
    void blockDownMoveDiffer() override;
    // Address: 0x0269EC04
    void blockDownMoveDifferFinish() override;
    // Address: 0x0269F674
    void blockMoveBreakCheck() override;

    // Address: 0x0269F410
    bool checkBlockWait() override;

    /**
     * @brief Restores the persistent state of the block across scene transitions, so that a destroyed/hit block stays that way.
     * @return Whether the block should still be active as opposed to destroyed.
     * @par Address: 0x0269EC1C
     */
    virtual bool checkSaveBuffer();

    // Address: 0x026A0404
    virtual void hitObjBgInitial()
    {
    }

    // Address: 0x026A0408
    virtual u8 getItemTypeParam()
    {
        return (mParam1 >> 28 & 1) << 4 | (mParam1 & 0xF);
    }

    // Address: 0x0269EFE4
    virtual void moveStartItemInitial();

    // Address: 0x026A0418
    virtual sead::Vector3f getItemAppearPos()
    {
        return mPos;
    }

    // Address: 0x0269F078
    virtual void executeParentType();
    // Address: 0x0269F25C
    virtual void setBreakBlock();
    // Address: 0x0269F33C
    virtual void setEffectBreakBlock();

    // Address: 0x026A0434
    virtual void checkInWater()
    {
    }

protected:
    // Address: 0x026A0438
    virtual void switchFlagOn_()
    {
    }

public:
    // Address: 0x026A043C
    virtual void checkPosSuddenly()
    {
    }

    // Address: 0x026A0440
    virtual u32 checkParentLost()
    {
        return 0;
    }

    // StateID_BlockWait            Address: 0x1021E8E0
    // initializeState_BlockWait    Address: 0x026A061C
    // executeState_BlockWait       Address: 0x026A0068
    // finalizeState_BlockWait      Address: 0x026A0620
    DECLARE_STATE_VIRTUAL_ID_BASE(ActorBlockBase, BlockWait)
    // StateID_BlockHitWait         Address: 0x1021E904
    // initializeState_BlockHitWait Address: 0x026A0624
    // executeState_BlockHitWait    Address: 0x026A0074
    // finalizeState_BlockHitWait   Address: 0x026A0628
    DECLARE_STATE_VIRTUAL_ID_BASE(ActorBlockBase, BlockHitWait)

    // Address: 0x0269ED4C
    void continueStarCheck();

    // Address: 0x026A0448
    static void checkRevFootR99(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x026A0450
    static void checkRevHeadR99(ObjBgBase* ob_self, BgCollision* bc_other);
    // Address: 0x026A0458
    static void checkRevWallR99(ObjBgBase* ob_self, BgCollision* bc_other, Dir direction);

    // Address: 0x0269F68C
    static void checkRevWall(ObjBgBase* ob_self, BgCollision* bc_other, Dir direction);

    // Address: 0x0269F6C8
    bool initial(bool register_collider, bool set_revision_wall_callback);
    // Address: 0x0269FB30
    void createParentTypeSet();
    // Address: 0x0269E9EC
    void commonMoveFinish();

    // Address: 0x0269F5DC
    void objbgKazanHitCheck();
    // Address: 0x0269FBC4
    void objbgHitCheck();

    // Address: 0x0269F984
    void changeObjBgUnitInfo();

    // Address: 0x0269FE40
    sead::Vector3f getItemAngleAppearPos();

    // Address: 0x0269FA2C
    BlockInItem getItemBlockInType();
    // Address: 0x0269FAB0
    BlockInItem getPramfromItemBlockInType(u32 index);

    // Address: 0x0269ED70
    void moveStartItemCreateSet();

public:
    f32 getItemCreateZPos() const
    {
        return mItemCreateZPos;
    }

    f32 getItemCreateYOffsetUpSingle() const
    {
        return mItemCreateYOffsetUpSingle;
    }

    f32 getItemCreateYOffsetDownSingle() const
    {
        return mItemCreateYOffsetDownSingle;
    }

    f32 getItemCreateYOffsetUpMulti() const
    {
        return mItemCreateYOffsetUpMulti;
    }

    f32 getItemCreateYOffsetDownMulti() const
    {
        return mItemCreateYOffsetDownMulti;
    }

    PanelType getType() const
    {
        return mType;
    }

    bool getScreenOutCheckEnable() const
    {
        return mScreenOutCheckEnable;
    }

    void setItemCreateZPos(f32 pos)
    {
        mItemCreateZPos = pos;
    }

    void setItemCreateYOffsetUpSingle(f32 offset)
    {
        mItemCreateYOffsetUpSingle = offset;
    }

    void setItemCreateYOffsetDownSingle(f32 offset)
    {
        mItemCreateYOffsetDownSingle = offset;
    }

    void setItemCreateYOffsetUpMulti(f32 offset)
    {
        mItemCreateYOffsetUpMulti = offset;
    }

    void setItemCreateYOffsetDownMulti(f32 offset)
    {
        mItemCreateYOffsetDownMulti = offset;
    }

    void setType(PanelType type)
    {
        mType = type;
    }

    void setScreenOutCheckEnable(bool screen_out_check)
    {
        mScreenOutCheckEnable = screen_out_check;
    }

    PanelType getBlockType() const
    {
        return mType;
    }

    /**
     * @brief Not in NSMBU, but added here for utility.
     */
    void forceItemCreateSet(u8 player_no_2, s32 hit_player_no, bool down, bool reset_scale)
    {
        mPlayerNo2 = player_no_2;
        mHitPlayerNo = hit_player_no;

        if (down)
        {
            mSpawnDirection = cDir_Down;
        }
        else
        {
            mSpawnDirection = cDir_Up;
        }

        moveStartItemInitial();

        if (down)
        {
            blockDownMoveDiffer();
        }
        else
        {
            blockUpMoveDiffer();
        }

        if (reset_scale)
        {
            mScale = sead::Vector3f::ones;
        }
    }

public:
    /**
     * @brief 8.0f
     * @par Address: 0x100E6910
     */
    static const f32 cGetItemRadius;

protected:
    f32       mItemCreateZPos;
    f32       mItemCreateYOffsetUpSingle;
    f32       mItemCreateYOffsetDownSingle;
    f32       mItemCreateYOffsetUpMulti;
    f32       mItemCreateYOffsetDownMulti;
    PanelType mType;
    u32       _1cc0;
    u8        _1cc4;
    u8        _1cc5;
    u8        _1cc6;
    u32       _1cc8;
    bool      mScreenOutCheckEnable;      // Initialized to true
    u8        _1ccd;
};
static_assert(sizeof(ActorBlockBase) == 0x1CD0, "ActorBlockBase size mismatch");
