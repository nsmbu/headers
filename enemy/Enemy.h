#pragma once

#include <actor/ActorState.h>
#include <audio/GameAudio.h>
#include <enemy/ComboScore.h>
#include <enemy/EnemyChibiBubbleCallback.h>
#include <enemy/EnemyCollTimer.h>
#include <enemy/EnemyDeathInfo.h>
#include <enemy/EnemyFumiCheck.h>
#include <enemy/IceManager.h>
#include <state/MStateVirtualID.h>

class PlayerBase;

#define ENEMY_DIE_FALL_INIT_SPEED_X 1.5f
#define ENEMY_DIE_FALL_INIT_SPEED_Y 3.9f
#define ENEMY_DIE_FALL_SPEED_Y      3.0

#define ENEMY_FUMI_JUMP_SPEED_Y     0.2815f

class Collision;

// vtbl Address: 0x1007209C
class Enemy : public ActorMultiState
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9EEC
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9EF0
    SEAD_RTTI_OVERRIDE(Enemy, ActorMultiState)

public:
    static const s32 cNoHitPlayerTimerDefault = 5; //? Looks like this was increased to 30 in Ounce?
    /**
     * @brief [1.5f, -1.5f]
     * @warning Only indexable with `cDir_Right` and `cDir_Left`. Anything else is out of bounds.
     * @par Address: 0x10072064
     */
    static const f32 cBaseFallSpeedX[cDir_NumX];
    /**
     * @brief 0.2815f
     * @par Address: 0x1007206C
     */
    static const f32 cFumiJumpSpeedY;
    /**
     * @brief -0.1875f
     * @par Address: 0x10072070
     */
    static const f32 cGravity;
    /**
     * @brief 3.0f
     * @par Address: 0x10072074
     */
    static const f32 cFallSpeedY;
    /**
     * @brief -4.0f
     * @par Address: 0x10072078
     */
    static const f32 cFallYmax;
    /**
     * @brief 4.0f
     * @par Address: 0x1007207C
     */
    static const f32 cMaxXspeed;
    /**
     * @brief -4.0f
     * @par Address: 0x10072080
     */
    static const f32 cMaxYspeed;
    /**
     * @brief -0.0625f
     * @par Address: 0x10072084
     */
    static const f32 cWaterGravity;
    /**
     * @brief 1.5f
     * @par Address: 0x10072088
     */
    static const f32 cWaterMaxYspeed;
    /**
     * @brief -1.5f
     * @par Address: 0x1007208C
     */
    static const f32 cWaterFallMaxSpeed;
    /**
     * @brief 0.5f
     * @par Address: 0x10072090
     */
    static const f32 cWaterRollDecRate;
    /**
     * @brief Maps a 2D direction to a "facing" Y-angle.
     * @details Applies a slight rotational bias towards the camera that prevents the actor from facing perfectly perpendicular to the viewer.
     *          This ensures actors remain visually clear and recognizable when facing either direction.
     * @warning Only indexable with `cDir_Right` and `cDir_Left`. Anything else is out of bounds.
     * @par Address: 0x10200DD8
     */
    static const Angle cBaseAngleY[cDir_NumX];
    /**
     * @brief [0x04000000, 0xFC000000]
     * @par Address: 0x10200DE0
     */
    static const Angle cBaseAngleYAdd[cDir_NumX];
    /**
     * @brief Maps a 2D direction to a sign multiplier [1, -1].
     * @details Useful for compacting ternaries for left/right->negative/positive into a multiplication operation.
     * @code{.cpp}
     * // Instead of branching:
     * float speed = (mDirection == cDir_Right) ? 2.0f : -2.0f;
     * // Use multiplication:
     * float speed = cEnMuki[mDirection] * 2.0f;
     * @endcode
     * @warning Only indexable with `cDir_Right` and `cDir_Left`. Anything else is out of bounds.
     * @par Address: 0x10072094
     */
    static const s8 cEnMuki[cDir_NumX];
    /**
     * @brief -1.125f
     * @par Address: 0x10200DE8
     */
    static const f32 cWireNetFallSpeedX[cDir_NumX];

    static const u32 cWireLineBit = 0x020103;

public:
    enum FumiEffect
    {
        cFumiEffect_Normal = 0,
        cFumiEffect_Step,
        cFumiEffect_NoEffect
    };

    enum EnFlag
    {
        cEnFlag_Shell               = 1 <<  0,
        cEnFlag_Carry               = 1 <<  1,
        cEnFlag_9                   = 1 <<  9,  // Immune to penguin slide?
        cEnFlag_16                  = 1 << 16,
        cEnFlag_NoCeilCheckPlayer   = 1 << 24
    };

public:
    // Address: 0x02328494
    Enemy(const ActorCreateParameter& param);

    // Address: 0x02328644
    bool preExecute() override;

    // Address: 0x02328914
    void blockHitInit() override;

    // Address: 0x02330404
    void changeState(const StateID& state_id) override;

    // Address: 0x02328608
    void setNicePointDeath();

    // Address: 0x02328AEC
    bool areaXYCheck(f32 x, f32 y) const;

    // Address: 0x0232A848
    virtual bool switchOffJump()
    {
        return false;
    }

    // Address: 0x0232A850
    bool lineBoundaryCheck(Actor*);

    // Address: 0x02328B84
    virtual bool setDamage(Collision* cc_self, Collision* cc_other);

    // Address: 0x02328C50
    static void normalCollisionCheck(Collision* cc_self, Collision* cc_other);

    // Address: 0x02328C24
    static bool CeilCheck(f32 pos_y, Collision* cc);

    // Address: 0x0232910C
    virtual bool checkComboClap(s32 combo_cnt) const;

    // Address: 0x02329130
    s32 calcPlayerFumiCnt(Actor* player);

    // Address: 0x02329168
    void fallBound(f32 eps_y, f32 scale_x, f32 scale_y);

    // Address: 0x0232CAEC
    bool isDead() const;
    // Address: 0x0232CCE8
    void setDeadMode(const Actor& actor);

    // Address: 0x0232CE28
    void cancelCarryByPlayer() const;

    /**
     * @brief Callback for spawning ice blocks when frozen by an ice flower.
     * @return Forward the return value of the `createIce()` method call.
     * @details Implement this function by calling `mIceMgr.createIce()` with your custom `IceInfo`.
     * @par Address: 0x023304F8
     */
    virtual bool createIceActor();
    // Address: 0x023310BC
    virtual void setIceAnm();
    // Address: 0x023310C0
    virtual void returnAnmIce();
    // Address: 0x02330568
    virtual void returnStateIce();

    // Address: 0x0232A858
    virtual void updateByOther();

    /**
     * @brief Calls updateByOther if not currently frozen. 
     * @par Address: 0x023291DC
     */
    void updateIfNotIce();

    // Address: 0x0232A85C
    virtual bool getRideCount() const;

    // Address: 0x023291F8
    virtual bool enDamageCheck(Collision* cc_self, Collision* cc_other);
    // Address: 0x02329250
    virtual bool plDamageCheck(Collision* cc_self, Collision* cc_other);
    // Address: 0x02329520
    virtual bool enShadowkunCheck(bool& dead, Collision* cc_self, Collision* cc_other);
    // Address: 0x02329578
    virtual void hitYoshiEat(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232957C
    virtual bool yoshiDamageCheck(Collision* cc_self, Collision* cc_other);
    // Address: 0x023296E8
    virtual bool chibiDamageCheck(Collision* cc_self, Collision* cc_other);
    // Address: 0x02329800
    virtual bool etcDamageCheck(Collision* cc_self, Collision* cc_other);

    // Address: 0x023299F0
    virtual void normalVsEnHitCheck(Collision* cc_self, Collision* cc_other);
    // Address: 0x023299F4
    virtual void normalVsPlHitCheck(Collision* cc_self, Collision* cc_other);
    // Address: 0x02329A04
    virtual void normalVsYoshiHitCheck(Collision* cc_self, Collision* cc_other);
    // Address: 0x02329A08
    virtual void normalVsChibiHitCheck(Collision* cc_self, Collision* cc_other);

    // Address: 0x0232CE84
    virtual bool hitCallbackStar(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232CF20
    virtual bool hitCallbackSlip(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D014
    virtual bool hitCallbackSpin(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D0E4
    virtual bool hitCallbackWireNet(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D240
    virtual bool hitCallbackHipAttk(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D3B4
    virtual bool hitCallbackYoshiHipAttk(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D48C
    virtual bool hitCallbackPenguinSlide(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D49C
    virtual bool hitCallbackCannon(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D56C
    virtual bool hitCallbackMusasabiFly(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D57C
    virtual bool hitCallbackShell(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D70C
    virtual bool hitCallbackFire(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D7A4
    virtual bool hitCallbackIce(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D824
    virtual bool hitCallbackYoshiBullet(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232D938
    virtual bool hitCallbackYoshiFire(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232DA04
    virtual bool hitCallbackChibiMouth(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232DA0C
    virtual bool hitCallbackChibiLight(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232DA14
    virtual bool hitCallbackChibiStar(Collision* cc_self, Collision* cc_other);
    // Address: 0x0232DA24
    virtual bool hitCallbackShadowkun(bool& dead, Collision* cc_self, Collision* cc_other);
    // Address: 0x0232DA34
    void setDeathInfoFumi(const Actor& player, const sead::Vector2f& speed, const StateID& state_id);
    // Address: 0x0232CBA4
    void setDeathInfoCommon(Dir direction, s32 player_no = -1, s32 score_type = ScoreMgr::cScoreType_Invalid);
    // Address: 0x0232CB08
    void setDeathInfoCommon(const sead::Vector2f* speeds, Dir direction, s32 player_no = -1, s32 score_type = ScoreMgr::cScoreType_Invalid);

    // Address: 0x0232DAF0
    virtual void setDeathInfoQuake(QuakeType type);

    // Address: 0x0232CC98
    void setDeathInfoSpinFumi(const Actor& player);
    // Address: 0x0232D31C
    void setDeathInfoYoshiFumi(const Actor& player);

    // Address: 0x0232DC88
    void setDeathInfoSmoke(const Actor* actor) override;

    // Address: 0x0232DD48
    virtual void setDeathInfoIceBreak();
    // Address: 0x0232DD90
    void setDeathInfoIceVanish();

    // Address: 0x0232DE90
    void setDeathInfoOther(const Actor* actor);

    // Address: 0x0232DF14
    void setDeathInfoHasami();

protected:
    // Address: 0x0232E048
    virtual bool setDeathInfoStar_(Collision* cc_self, Collision* cc_other);

public:
    // Address: 0x0232E144
    Angle calcDieAngle(Angle ang);

    // Address: 0x0232E1A4
    bool setDrcTouchActorDeath(const sead::Vector2f& pos) override;

    /**
    * @return Enemy is on ground and can be damaged by quake (e.g. POW block).
    * @par Address: 0x0232E2EC
    */
    virtual bool isQuakeDamage() const;

    // Address: 0x0232E2F8
    virtual void setDeathSoundFire() const;
    // Address: 0x0232E358
    virtual void setDeathSoundHipAttk() const;
    // Address: 0x0232CE94
    void setDeathSoundSlip(const PlayerBase& player) const;

    // Address: 0x0232E3FC
    void initializeStateDieCommon();

protected:
    // Address: 0x0232E4A8
    void setDeathInfoChibiBubble_(const Actor* bubble);

public:

    // Address: 0x0232D694
    void createEnemyDamageCoin(Dir dir);

    /**
     * @note Not inline in Wii.
     */
    static void fireballInvalid(const Collision* cc_other)
    {
        GameAudio::getAudioObjMap()->startSound("SE_OBJ_FIREBALL_DISAPP", cc_other->getOwner()->getPos());
    }

    // Address: 0x02329A0C
    static void iceballInvalid(const Collision& cc_other);

    // Address: Deleted
    void slipBound(Actor*);

    /**
     * @brief Process a collision with a player and return which type occurred.
     * @param se_type Which type of sounds/particles to play for this collision.
     * @par Address: 0x02329B88
     */
    EnemyFumiProc::FumiResult EnemyFumiCheck(const Collision& cc_self, const Collision& cc_other, FumiEffect se_type);

    // Address: 0x02329B6C
    void spinFumiScoreSet(PlayerBase* player);

    // Address: 0x02329EA4
    virtual void fumiJumpSet(PlayerBase* player) const;
    // Address: 0x02329FA8
    virtual void fumiScoreSet(PlayerBase* player);

    // Address: 0x02329FAC
    virtual void yoshiFumiJumpSet(PlayerBase* player) const;
    // Address: 0x02329FB0
    virtual void yoshiFumiScoreSet(PlayerBase* player);

    // Address: 0x02329FC0
    virtual void mameFumiJumpSet(PlayerBase* player) const;

    // Address: 0x02329E54
    static void playerFumiJump(PlayerBase* player, f32 speed_y);

    // Address: 0x02329EC0
    void setFumiComboScore(Actor* player);

    // Address: 0x0232A094
    virtual void fumiSE(const PlayerBase& player) const;
    // Address: 0x0232A118
    virtual void fumiEffect(Actor* player) const;

    // Address: 0x0232A1BC
    virtual void spinfumiSE(const PlayerBase& player) const;
    
    /**
     * @brief No longer virtual...
     * @par Address: 0x02329B20
     */
    void spinfumiEffect(const Actor& player) const;

    // Address: 0x0232A240
    virtual void mameFumiSE() const;
    // Address: 0x0232A24C
    virtual void mameFumiEffect(PlayerBase* player) const;

    // Address: 0x0232A250
    virtual void yoshifumiSE(const PlayerBase& player) const;

    // Address: 0x02329AA8
    void SEFromCenter(const char* label/*, StartSoundParams* */) const;

protected:
    // Address: 0x0232A008
    void SECommon_(s32 combo_cnt, const char* const*, u32 combo_max/*, StartSoundParams* */) const;

public:
    // Address: 0x0232A088
    void fumiSECommon(const PlayerBase& player, const char* const* combo_se, u32 combo_max/*, StartSoundParams* */) const;

    // Address: 0x023288BC
    void hitdamageEffect(const sead::Vector3f& pos) const;

    // Address: 0x0232A2D4
    virtual void hipatkEffect(const sead::Vector3f& effect_pos) const;

    /**
     * @brief Adds 2.0f to Y-speed. Used for Quake jumps.
     * @par Address: 0x0232A2E4
     */
    virtual void enHaneInit();

    /**
     * @return Whether the enemy is inside the camera view.
     * @par Address: 0x0232A2FC
     */
    virtual bool checkDispIn() const;

    /**
     * @brief Callback for ChibiYoshiBubbleData
     * @par Address: 0x0232A364
     */
    virtual void enemyChibiBubbleHit_(Actor* bubble);
    /**
     * @brief Callback for ChibiYoshiBubbleData
     * @par Address: 0x0232A418
     */
    virtual void enemyChibiBubbleChase_(Actor* bubble);
    /**
     * @brief Callback for ChibiYoshiBubbleData
     * @par Address: 0x0232A4CC
     */
    virtual void enemyChibiBubbleCatch_(Actor* bubble);
    /**
     * @brief Callback for ChibiYoshiBubbleData
     * @par Address: 0x0232A864
     */
    virtual void enemyChibiBubbleBurst_(Actor* bubble);

public:
    // ------------------------------------ Helper Inlinez ------------------------------------ //

    inline void setDeathInfoFumi(const Actor& player, const sead::Vector2f& speed)
    {
        setDeathInfoFumi(player, speed, StateID_DieFumi);
    }

    inline void setDeathInfoFumiFall(const Actor& player, const sead::Vector2f& speed)
    {
        setDeathInfoFumi(player, speed, StateID_DieFall);
    }

    inline void setDeathInfoFumiOther(const Actor& player, const sead::Vector2f& speed)
    {
        setDeathInfoFumi(player, speed, StateID_DieOther);
    }

    inline void stepFumiSE()
    {
        SEFromCenter("SE_EMY_CMN_STEP");
    }

    inline void mameStepFumiSE()
    {
        SEFromCenter("SE_EMY_MAME_STEP");
    }

    inline void yoshiStepFumiSE()
    {
        SEFromCenter("SE_EMY_YOSHI_STEP");
    }

public:
    // ------------------------------------ EnemyDeath.cpp ------------------------------------ //

    // StateID_DieFumi                Address: 0x10200FB0
    // initializeState_DieFumi        Address: 0x0232E518
    // executeState_DieFumi           Address: 0x0232E5E8
    // finalizeState_DieFumi          Address: 0x0232EED0
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, DieFumi)
    // StateID_DieFall                Address: 0x10200FD4
    // initializeState_DieFall        Address: 0x0232E63C
    // executeState_DieFall           Address: 0x0232E640
    // finalizeState_DieFall          Address: 0x0232EED4
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, DieFall)
    // StateID_DieYoshiFumi           Address: 0x10200FF8
    // initializeState_DieYoshiFumi   Address: 0x0232E72C
    // executeState_DieYoshiFumi      Address: 0x0232E79C
    // finalizeState_DieYoshiFumi     Address: 0x0232EED8
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, DieYoshiFumi)
    // StateID_DieSmoke               Address: 0x1020101C
    // initializeState_DieSmoke       Address: 0x0232E7A8
    // executeState_DieSmoke          Address: 0x0232E7B8
    // finalizeState_DieSmoke         Address: 0x0232EEDC
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, DieSmoke)
    // StateID_DieIceVanish           Address: 0x10201040
    // initializeState_DieIceVanish   Address: 0x0232E7C4
    // executeState_DieIceVanish      Address: 0x0232E7C8
    // finalizeState_DieIceVanish     Address: 0x0232EEE0
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, DieIceVanish)
    // StateID_DieOther               Address: 0x10201064
    // initializeState_DieOther       Address: 0x0232E7D4
    // executeState_DieOther          Address: 0x0232EEE4
    // finalizeState_DieOther         Address: 0x0232EEE8
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, DieOther)
    // StateID_DieChibiBubble         Address: 0x10201088
    // initializeState_DieChibiBubble Address: 0x0232E7E0
    // executeState_DieChibiBubble    Address: 0x0232EEEC
    // finalizeState_DieChibiBubble   Address: 0x0232EEF0
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, StateID_DieChibiBubble)

public:
    /**
     * @brief 1.3 * cDefaultGravity
     * @par Address: 0x102010AC
     */
    static const f32 cDeadFallGravity;
    // Address: 0x10072EA8
    static const f32 cDeadFallSpeedY;
    // Address: 0x10072EAC
    static const f32 cDeadFallMaxSpeedY;

    static const s32 cDeadFallSpinSpeed = 0x0C000000;

public:
    // ------------------------------------ EnemyState.cpp ------------------------------------ //

    // StateID_EatIn                Address: 0x1020111C
    // initializeState_EatIn        Address: 0x023305E4
    // executeState_EatIn           Address: 0x023305EC
    // finalizeState_EatIn          Address: 0x023310C4
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, EatIn)
    // StateID_EatNow               Address: 0x10201140
    // initializeState_EatNow       Address: 0x023310C8
    // executeState_EatNow          Address: 0x023310CC
    // finalizeState_EatNow         Address: 0x023310D0
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, EatNow)
    // StateID_EatOut               Address: 0x10201164
    // initializeState_EatOut       Address: 0x023310D4
    // executeState_EatOut          Address: 0x023310D8
    // finalizeState_EatOut         Address: 0x023310DC
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, EatOut)
    // StateID_ChibiEatIn           Address: 0x10201188
    // initializeState_ChibiEatIn   Address: 0x023306E8
    // executeState_ChibiEatIn      Address: 0x023306F0
    // finalizeState_ChibiEatIn     Address: 0x023310E0
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, ChibiEatIn)
    // StateID_ChibiEatNow          Address: 0x102011AC
    // initializeState_ChibiEatNow  Address: 0x023310E4
    // executeState_ChibiEatNow     Address: 0x023310E8
    // finalizeState_ChibiEatNow    Address: 0x023310EC
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, ChibiEatNow)
    // StateID_ChibiEatOut          Address: 0x102011D0
    // initializeState_ChibiEatOut  Address: 0x023310F0
    // executeState_ChibiEatOut     Address: 0x023310F4
    // finalizeState_ChibiEatOut    Address: 0x023310F8
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, ChibiEatOut)
    // StateID_Bubble               Address: 0x102011F4
    // initializeState_Bubble       Address: 0x023310FC
    // executeState_Bubble          Address: 0x02331100
    // finalizeState_Bubble         Address: 0x02331104
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, Bubble)
    // StateID_Ice                  Address: 0x10201218
    // initializeState_Ice          Address: 0x02330720
    // executeState_Ice             Address: 0x023307A0
    // finalizeState_Ice            Address: 0x02330944
    DECLARE_STATE_VIRTUAL_ID_BASE(Enemy, Ice)

protected:
    EnemyDeathInfo          mDeathInfo;
    EnemyCollTimer          mPlayerNoHitTimer;
    sead::BitFlag32         mEnFlag;            // See EnFlag
    IceManager                  mIceMgr;
    EnemyChibiBubbleCallback  mChibiYoshiBubbleData;
    EnemyFumiProc           mFumiProc;
    u16                     mStateTimer;
    u16                     mStateSubTimer;
    u32                     _1870;
    u8                      mDieDirection;
    u8                      mPreIceDirection;   // Maybe?
    ComboScore              mCombo;
    bool                    mIsDamageFrame;
    bool                    mIsSpinFumiFrame;
    s8                      _187e;
};
static_assert(sizeof(Enemy) == 0x1880, "Enemy size mismatch");
