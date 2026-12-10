#pragma once

#include <actor/ActorState.h>
#include <actor/EatCallback.h>
#include <collision/BgCollision.h>
#include <collision/DrcTouchCallBack.h>
#include <state/MStateVirtualID.h>
#include <graphics/AnimModel.h>

/*
ItemBase::hitCollisionCallBack(Collision*, Collision*)
ItemBase::resetDaleteFlash()
ItemBase::onlyItemPosMove()

ItemBase::checkWaterBgOnePoint()
ItemBase::calcJugemCatchPos()
ItemBase::calcJMusasabiCatchPos()
ItemBase::getCheckAkoya()
ItemBase::checkOnAkoya()
ItemBase::changeStateMode_()

ItemBase::checkDokanUnitNo()

ItemBase::checkWaterIn()
ItemBase::checkWaterInPos(float&, sead::Vector3<float>&)
ItemBase::setEffectAirWater(BgCollision::AirWaterFaceInfo&)
ItemBase::checkAirWaterIn()
ItemBase::checkLavaIn()
ItemBase::burstDelete(bool, bool)
ItemBase::checkToranpolin()
ItemBase::dropBgcheck(bool)
ItemBase::landingEffectSet()
ItemBase::getPriorityZpos()
ItemBase::checktBgInsertDelete()
ItemBase::checkLineObjBg(int)

ItemBase::checkDrcBlockOnePointBg(sead::Vector2<float>&)
ItemBase::checkCreatePointBg(unsigned char)
ItemBase::checkCreateOnePointBg()
ItemBase::eatOutLineCheck()
ItemBase::releaseCc()
ItemBase::decEggTimer()

ItemBase::setNoGetItemTimer(int)
ItemBase::sandEffectSet()

ItemBase::appearEffectMove()
ItemBase::dropEffectMove()
ItemBase::itemGetEffectSet()

ItemBase::startDrcTouch()
ItemBase::soundTriggerDispCullCheck_()

ItemBase::soundTriggerCheck()
ItemBase::flashDemoPlayerHeadPosSet_()
ItemBase::checkOnePointWater()
ItemBase::setRemoconShock(int)
ItemBase::setPatarnRemoconShock(int)

ItemBase::checkEatThrowNo()
ItemBase::changeDirMusasabiItem()
ItemBase::blockLinkSearch_(int)
ItemBase::multiBlockLinkSearch_()
ItemBase::blockLinkCut_()
ItemBase::blockLinkCheck_()

ItemBase::cMaxXSpeed
ItemBase::cMaxYSpeed
ItemBase::cGravity
ItemBase::cJumpUpYSpeed
ItemBase::cCreateBlockZpos
ItemBase::cJugemThrowZpos
ItemBase::cToranpolinJumpYSpeed
ItemBase::cBlockHitJumpYSpeed
ItemBase::cWaitJumpYSpeed
ItemBase::cSoundTrgJumpYSpeed
ItemBase::cBigHanachanJumpYSpeed
ItemBase::cXSpeed

*/

class Yoshi;
class ItemBase;

// vtbl Address: 0x100C09BC
class ItemBaseEatCallback : public EatCallback
{
public:
    ItemBaseEatCallback(ItemBase* owner, UniqueID owner_id);

    // Address: 0x02517324
    bool setEatTongue(Actor* yoshi) override;
    // Address: 0x0251DAA8
    void setEatMouth(Actor* yoshi) override;
    // Address: 0x02517394
    bool setEatSpitOut(Actor* yoshi) override;
};

// vtbl Address: 0x100C0CB4
class ItemBaseDrcTouchCallBack : public DrcTouchCallBack
{
public:
    // Address: 0x0251715C
    bool startTouchCollision(Collision* collision, const sead::Vector2f& pos) override;
};

// vtbl Address: 0x100C0A1C
class ItemBase : public ActorMultiState
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9E58
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9EDC
    SEAD_RTTI_OVERRIDE(ItemBase, ActorMultiState)

protected:
    enum Type
    {
        cType_Mushroom = 0,
        cType_FireFlower,
        cType_Star,
        cType_IceFlower,
        cType_LifeMushroom,
        cType_PropellerMushroom,
        cType_MiniMushroom,
        cType_PenguinMushroom,
        cType_SquirrelMushroom,
        cType_LifeMoon = 12,
        cType_DRCStar = 13
    };

public:
    // Address: 0x02517448
    ItemBase(const ActorCreateParameter& param);
    // Address: 0x0251DCAC
    ~ItemBase() override;

    // Address: 0x025176EC
    bool draw() override;

    // Address: 0x02517BD0
    void allEnemyDeathEffSet() override;
    // Address: 0x02517C20
    void waterSplashEffect(const sead::Vector3f& pos) override;
    // Address: 0x02517D5C
    void yoganSplashEffect(const sead::Vector3f& pos) override;
    // Address: 0x02517E18
    void yoganWaveSplashEffect(const sead::Vector3f& pos) override;
    // Address: 0x02517ED4
    void poisonSplashEffect(const sead::Vector3f& pos) override;
    // Address: 0x0251DC3C
    void beginFunsui() override;
    // Address: 0x0251DC40
    void endFunsui(f32 speed_y) override;
    // Address: 0x0251771C
    void reactQuake(QuakeType type) override;

    // TODO: some of these are inline:

    // Address: 0x0251DC14
    virtual void nextNormalMoveStateChange();
    // Address: 0x0251DC18
    virtual void anmBlockUpOutSet();
    // Address: 0x0251DC1C
    virtual void anmBlockDownOutSet();
    // Address: 0x0251DC20
    virtual void anmWaitSet();
    // Address: 0x0251DC24
    virtual void anmFlashWaitSet();
    // Address: 0x0251DC28
    virtual void anmDropSet();
    // Address: 0x0251784C
    virtual void baseCollisionSet();
    // Address: 0x0251DC34
    virtual bool checkGetItem();
    // Address: 0x025178C0
    virtual void baseFootBgCheckDataSet();
    // Address: 0x02517908
    virtual void baseHeadBgCheckDataSet();
    // Address: 0x02517950
    virtual void baseWallBgCheckDataSet();
    // Address: 0x02517A40
    virtual void dropBgCheckInitSet();
    // Address: 0x02517A84
    virtual void YoshiEatCollisionSet();
    // Address: 0x02517B3C
    virtual void soundTriggerWaterJumpSpeedSet();
    // Address: 0x0251DC4C
    virtual void finishEatOutNextState();
    // Address: 0x02517B4C
    virtual bool startDrcTouchTrg();

    // StateID_DropMove                         Address: //!
    // initializeState_DropMove                 Address: 0x0251bbe8
    // executeState_DropMove                    Address: 0x0251bc88
    // finalizeState_DropMove                   Address: 0x0251dc94
    DECLARE_STATE_VIRTUAL_ID_BASE(ItemBase, DropMove)
    // StateID_ObliquelyJumpMove                Address: //!
    // initializeState_ObliquelyJumpMove        Address: 0x0251bd60
    // executeState_ObliquelyJumpMove           Address: 0x0251beac
    // finalizeState_ObliquelyJumpMove          Address: 0x0251dc98
    DECLARE_STATE_VIRTUAL_ID_BASE(ItemBase, ObliquelyJumpMove)
    // StateID_BlockAppearMultiJumpUp           Address: //!
    // initializeState_BlockAppearMultiJumpUp   Address: 0x0251c0d8
    // executeState_BlockAppearMultiJumpUp      Address: 0x0251c29c
    // finalizeState_BlockAppearMultiJumpUp     Address: 0x0251dc9c
    DECLARE_STATE_VIRTUAL_ID_BASE(ItemBase, BlockAppearMultiJumpUp)
    // StateID_BlockAppearMultiJumpDown         Address: //!
    // initializeState_BlockAppearMultiJumpDown Address: 0x0251c2ac
    // executeState_BlockAppearMultiJumpDown    Address: 0x0251c414
    // finalizeState_BlockAppearMultiJumpDown   Address: 0x0251dca0
    DECLARE_STATE_VIRTUAL_ID_BASE(ItemBase, BlockAppearMultiJumpDown)
    // StateID_CreateUpJump                     Address: //!
    // initializeState_CreateUpJump             Address: 0x0251c424
    // executeState_CreateUpJump                Address: 0x0251c530
    // finalizeState_CreateUpJump               Address: 0x0251dca4
    DECLARE_STATE_VIRTUAL_ID_BASE(ItemBase, CreateUpJump)
    // StateID_EatOut                           Address: //!
    // initializeState_EatOut                   Address: 0x0251c5fc
    // executeState_EatOut                      Address: 0x0251c714
    // finalizeState_EatOut                     Address: 0x0251dca8
    DECLARE_STATE_VIRTUAL_ID_BASE(ItemBase, EatOut)

    // StateID_BlockAppearUpDemo                Address: //!
    // initializeState_BlockAppearUpDemo        Address: //!
    // executeState_BlockAppearUpDemo           Address: //!
    // finalizeState_BlockAppearUpDemo          Address: //!
    DECLARE_STATE_ID(ItemBase, BlockAppearUpDemo)
    // StateID_BlockAppearDownDemo              Address: //!
    // initializeState_BlockAppearDownDemo      Address: //!
    // executeState_BlockAppearDownDemo         Address: //!
    // finalizeState_BlockAppearDownDemo        Address: //!
    DECLARE_STATE_ID(ItemBase, BlockAppearDownDemo)
    // StateID_FreeDrop                         Address: //!
    // initializeState_FreeDrop                 Address: //!
    // executeState_FreeDrop                    Address: //!
    // finalizeState_FreeDrop                   Address: //!
    DECLARE_STATE_ID(ItemBase, FreeDrop)
    // StateID_RedCoinFlashDemo                 Address: //!
    // initializeState_RedCoinFlashDemo         Address: //!
    // executeState_RedCoinFlashDemo            Address: //!
    // finalizeState_RedCoinFlashDemo           Address: //!
    DECLARE_STATE_ID(ItemBase, RedCoinFlashDemo)
    // StateID_JugemHold                        Address: //!
    // initializeState_JugemHold                Address: //!
    // executeState_JugemHold                   Address: //!
    // finalizeState_JugemHold                  Address: //!
    DECLARE_STATE_ID(ItemBase, JugemHold)
    // StateID_JugemThrow                       Address: //!
    // initializeState_JugemThrow               Address: //!
    // executeState_JugemThrow                  Address: //!
    // finalizeState_JugemThrow                 Address: //!
    DECLARE_STATE_ID(ItemBase, JugemThrow)
    // StateID_MusasabiHold                     Address: //!
    // initializeState_MusasabiHold             Address: //!
    // executeState_MusasabiHold                Address: //!
    // finalizeState_MusasabiHold               Address: //!
    DECLARE_STATE_ID(ItemBase, MusasabiHold)
    // StateID_MusasabiDown                     Address: //!
    // initializeState_MusasabiDown             Address: //!
    // executeState_MusasabiDown                Address: //!
    // finalizeState_MusasabiDown               Address: //!
    DECLARE_STATE_ID(ItemBase, MusasabiDown)
    // StateID_AkoyaLinkWait                    Address: //!
    // initializeState_AkoyaLinkWait            Address: //!
    // executeState_AkoyaLinkWait               Address: //!
    // finalizeState_AkoyaLinkWait              Address: //!
    DECLARE_STATE_ID(ItemBase, AkoyaLinkWait)
    // StateID_EatIn                            Address: //!
    // initializeState_EatIn                    Address: //!
    // executeState_EatIn                       Address: //!
    // finalizeState_EatIn                      Address: //!
    DECLARE_STATE_ID(ItemBase, EatIn)
    // StateID_EatNow                           Address: //!
    // initializeState_EatNow                   Address: //!
    // executeState_EatNow                      Address: //!
    // finalizeState_EatNow                     Address: //!
    DECLARE_STATE_ID(ItemBase, EatNow)

    // Address: 0x02518470
    void initializeSetState();
    // Address: 0x02519130
    void spawnDustParticles(); //! idk
    // Address: 0x02517F90
    void initialize();
    // Address: 0x02518A4C
    void calcModel();
    // Address: 0x02518F94
    void checkDaleteFlash();
    // Address: 0x025183AC
    void clearExecuteFlag();
    // Address: 0x025196E8
    bool commonGetItemCheck(s32* out, PlayerMode mode, bool);

    // Address: 0x02519580
    bool commonGetItem(u32, u32 Player);

    // Address: //!!
    Yoshi* getEatYoshiPtr() const;

public:
    /**
     * @brief [1.0f, -1.0f]
     * @par Address: 0x100C0974
     */
    static const f32 cXSpeed[2];

protected:
    sead::Vector2f                  _17c8;
    sead::Vector3f                  mPos2;
    sead::Vector3f                  mEffectPos;
    u8                              _17e8[0x1800 - 0x17E8];
    AnimModel*                      mItemModel;
    Animation*                      mItemAnim;
    Type                            mType;
    u32                             _180c;
    u32                             mAnimIDX;
    u32                             _1814;
    u32                             mUnkPlayerNo;
    u8                              _181c[0x1827 - 0x181C];
    bool                            mOnCreateCalled;
    bool                            mCollidedWithLog;
    u8                              _1829[0x1830 - 0x1829];
    s32                             mCollidingPlayerNo;
    u8                              _1834[0x1858 - 0x1834];
    u16                             _1858;
    s8                              mYoshiEatenPlayerNo;
    u8                              _185B;
    u16                             _185c;
    u8                              _185e;
    bool                            mCollidedWithGiantWiggler;
    u8                              _1860[0x1864 - 0x1860];
    ItemBaseEatCallback             mEatCallback;
    u8                              _1888[0x188C - 0x1888];
    u8                              mScaler[0x20];
    Collision                       mCollision2;
    BgCollision::AirWaterFaceInfo   mAirWaterHitFaceInfo;
    u8                              _19e4[0x1A00 - 0x19E4];
    u8                              mEffect[0x68]; // TODO: LevelEffect or OneTimeEffect?
    u8                              _1a6c[0x1A7E - 0x1A6C];
    bool                            mParentIsFlyingQBlockSpawner;
    u8                              _1a7f;
    sead::Vector3f                  _1a80;
    ItemBaseDrcTouchCallBack        mDrcTouchCallBack;
};
static_assert(sizeof(ItemBase) == 0x1A90, "ItemBase size mismatch");
