#pragma once

#include <collision/DrcTouchCallBack.h>
#include <map/UnitID.h>
#include <map_obj/BlockBase.h>
#include <map_obj/ObjBgCollisionCullCheck.h>
#include <map_obj/ParentLookMgr.h>

// vtbl Address: 0x1010787C
class ChangeBlockCoinDrcTouchObjBgCallBack : public DrcTouchCallBack
{
public:
    // Address: 0x027263B8
    bool startTouchObjBg(ObjBgBase* bg_collision, const sead::Vector2f& pos) override;
};
static_assert(sizeof(ChangeBlockCoinDrcTouchObjBgCallBack) == 4);

// vtbl Address: 0x101075AC
class ChangeBlockCoin : public BlockBase
{
    SEAD_RTTI_OVERRIDE(ChangeBlockCoin, BlockBase)

public:
    enum Form : u32
    {
        cForm_Coin = 0,
        cForm_Block = 1
    };
    static_assert(sizeof(Form) == 4, "ChangeBlockCoin::Form size mismatch");

public:
    // Address: 0x0272644C
    ChangeBlockCoin(const ActorCreateParameter& param);
    // Address: 0x02727BA4
    virtual ~ChangeBlockCoin() { }

    // Address: 0x02726610
    void blockUpMoveDiffer() override;
    // Address: 0x02726634
    void blockDownMoveDiffer() override;
    // Address: 0x02726644
    u32 checkTenCoinTimer() override;

    // Address: 0x02727984
    virtual void checkFlagSwitchBit()
    {
    }

    // Address: 0x027265BC
    virtual void coinGetInfoSave();

    // Address: 0x02727988
    virtual u32 checkModelCoin()
    {
        return 0;
    }

    // Address: 0x02727990
    virtual void initialCoinGravity()
    {
    }

    // Address: 0x02727994
    virtual void moveCoinGravity()
    {
    }

    /**
     * @brief Checks if current state is StateID_BlockChangeWait
     * @par Address: 0x02727998
    */
    virtual bool checkBlockWait()
    {
        return isState(StateID_BlockChangeWait);
    }

    // Address: 0x02726654
    virtual void onDrcTouch();

    // Address: 0x02726CC4
    void breakBlock();
    // Address: 0x02726DAC
    void checkHitBlock();
    // Address: 0x02726C28
    bool checkHitCoin();
    // Address: 0x02726EAC
    bool checkHitCoinSave();
    // Address: 0x027267A8
    void checkObjBgCulling();
    // Address: 0x027269B0
    void checkPswitchFlag();
    // Address: 0x027267C0
    bool getCoinSaveInfo();
    // Address: 0x02726814
    void getInfoSave();

    // Address: 0x027269A0
    void offHopCoinBlockFootBgCheck();
    // Address: 0x02726904
    void onHopCoinBlockFootBgCheck();

    // Address: 0x02726914
    void setBlockChangeObjBg();
    // Address: 0x027268AC
    void setCoinChangeObjBg();
    // Address: 0x02726C90
    void setHopCoinBlockFootBgCheck();
    // Address: 0x02726760
    bool setObjBgCulling();

    // StateID_BlockChangeWait           Address: 0x10220D90
    // initializeState_BlockChangeWait   Address: 0x02727B8C
    // executeState_BlockChangeWait      Address: 0x02726FE8
    // finalizeState_BlockChangeWait     Address: 0x02727B90
    DECLARE_STATE_ID(ChangeBlockCoin, BlockChangeWait)
    // StateID_BlockGravityChangeWait           Address: 0x10220DD0
    // initializeState_BlockGravityChangeWait   Address: 0x02727B98
    // executeState_BlockGravityChangeWait      Address: 0x027270EC
    // finalizeState_BlockGravityChangeWait     Address: 0x02727B9C
    DECLARE_STATE_ID(ChangeBlockCoin, BlockGravityChangeWait)
    // StateID_CoinChangeWait           Address: 0x10220D70
    // initializeState_CoinChangeWait   Address: 0x02727B84
    // executeState_CoinChangeWait      Address: 0x02726F58
    // finalizeState_CoinChangeWait     Address: 0x02727B88
    DECLARE_STATE_ID(ChangeBlockCoin, CoinChangeWait)
    // StateID_CoinGravityChangeWait           Address: 0x10220DB0
    // initializeState_CoinGravityChangeWait   Address: 0x02727038
    // executeState_CoinGravityChangeWait      Address: 0x02727048
    // finalizeState_CoinGravityChangeWait     Address: 0x02727B94
    DECLARE_STATE_ID(ChangeBlockCoin, CoinGravityChangeWait)
    // StateID_HopCoinJumpDemoMove           Address: 0x10220DF0
    // initializeState_HopCoinJumpDemoMove   Address: 0x02727134
    // executeState_HopCoinJumpDemoMove      Address: 0x0272729C
    // finalizeState_HopCoinJumpDemoMove     Address: 0x02727BA0
    DECLARE_STATE_ID(ChangeBlockCoin, HopCoinJumpDemoMove)

public:
    ChangeBlockCoinDrcTouchObjBgCallBack getDrcTouchCallback() const
    {
        return mDrcTouchCallback;
    }

    const sead::Vector3f& getPosForState() const
    {
        return mPosForState;
    }

public:
    /**
     * @brief -0.1875f
     * @par Address: 0x10107594
     */
    static const f32 cHopCoinJumpGravity;

    /**
     * @brief 3.0f
     * @par Address: 0x10107590
     */
    static const f32 cHopCoinJumpSpeed;

    /**
     * @brief 1.0f
     * @par Address: 0x1010758C
     */
    static const f32 cHopCoinXSpeedMax;
    /**
     * @brief -8.0f
     * @par Address: 0x10107580
     */
    static const f32 cHopCoinYSpeedMax;

protected:
    BgCollisionData           mFootCollision;
    sead::Vector3f            mPosForState;
    ParentLookMgr             mParentLookMgr;
    ObjBgCollisionCullCheck   mColliderActiveInfo;
    sead::Vector2f            mColliderActiveAreaSize;
    Form                      mForm;
    bool                      mPSwitchTransformed;
    UnitID                    mUnitID;
    ParentLookMgr::SearchType mParentSearchType;
    u32                       mParentMovementID;
    u8                        _1c7c[0x1C88 - 0x1C7C];
    bool                      mDisablePSwitchTransform;
    bool                      mIsCoin;
    u8                        _1c8a[0x1C90 - 0x1C8A];
    s32                       mCoinCollectPlayerNo;
    u16                       _1c94;
    u8                        _1c96[0x1CA0 - 0x1C98];
    ChangeBlockCoinDrcTouchObjBgCallBack mDrcTouchCallback;
  //u32                             _1ca4[4 / sizeof(u32)]; // Alignment???
};
static_assert(sizeof(ChangeBlockCoin) == 0x1CA8, "ChangeBlockCoin size mismatch");
