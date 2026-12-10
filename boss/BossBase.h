#pragma once

#include <actor/ActorSubMgr.h>
#include <actor/AttentionMgr.h>
#include <boss/BossDemo.h>
#include <collision/CollisionMgr.h>
#include <collision/DrcTouchCallBack.h>
#include <game/CoinBattleMgr.h>
#include <enemy/Enemy.h>
#include <enemy/EnemyBoyonMgr.h>
#include <player/PlayerEnum.h>

// vtbl Address: 0x10005E2C
class BossDrcTouchCallBack : public DrcTouchCallBack
{
public:
    // Address: 0x0202b8c0
    bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
};
static_assert(sizeof(BossDrcTouchCallBack) == sizeof(DrcTouchCallBack));

// vtbl Address: 0x1000562C
class BossBase : public Enemy
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable Address: 0x101E9F20
    // getRuntimeTypeInfoStatic()::typeInfo                               Address: 0x101E9F24
    SEAD_RTTI_OVERRIDE(BossBase, Enemy)

public:
    // Address: 0x0202B968
    BossBase(const ActorCreateParameter& param);

    ~BossBase() { }

protected:
    // Address: 0x0202BB68
    Result create() override;
    // Address: 0x0202BD0C
    bool preExecute() override;
    // Address: 0x0202BDDC
    void postExecute(MainState state) override;

    Result destroy() override
    {
        AttentionMgr::instance()->release(&mAttentionInfo);
        CollisionMgr::instance()->release(&mCollisionDrcTouch);
        return cResult_Success;
    }

    void removeCc() override
    {
        CollisionMgr::instance()->release(&mCollisionCheck);
        CollisionMgr::instance()->release(&mCollisionDrcTouch);
    }

    void reviveCc() override
    {
        CollisionMgr::instance()->entry(&mCollisionCheck);
        CollisionMgr::instance()->entry(&mCollisionDrcTouch);
    }

    // Address: 0x0202CE40
    bool setDrcTouchActorDeath(const sead::Vector2f& pos) override;

    void getDrawRange(sead::BoundBox2f* box) override
    {
        box->set(
            mPos.x - 48.0f, mPos.y,
            mPos.x + 48.0f, mPos.y + 96.0f
        );
    }

    // Address: 0x0202CEAC
    bool createIceActor() override;
    // Address: 0x0202CF64
    void returnStateIce() override;

    void updateByOther() override
    {
        calcModel_();
    }

    // Address: 0x0202BFDC
    void normalVsPlHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x0202C2B4
    void normalVsYoshiHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x0202DCC8
    bool hitCallbackStar(Collision* cc_self, Collision* cc_other) override;

    bool hitCallbackSlip(Collision* cc_self, Collision* cc_other) override
    {
        return false;
    }

    // Address: 0x0202C5D0
    bool hitCallbackSpin(Collision* cc_self, Collision* cc_other) override;

    bool hitCallbackWireNet(Collision* cc_self, Collision* cc_other) override
    {
        return false;
    }

    // Address: 0x0202C3AC
    bool hitCallbackHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x0202C5E0
    bool hitCallbackPenguinSlide(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x0202C8E0
    bool hitCallbackShell(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x0202C6D4
    bool hitCallbackFire(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x0202CBCC
    bool hitCallbackIce(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x0202CCB0
    void setDeathInfoQuake(QuakeType type) override;

    void setDeathInfoIceBreak() override
    {
        mIceMgr.removeIce();
        returnStateIce();
        reviveCc();
    }

    // Address: 0x0202CE00
    bool isQuakeDamage() const override;

    void fumiScoreSet(PlayerBase* player) override
    {
    }

    // StateID_DieFumi          Address: 0x101F09BC
    // initializeState_DieFumi  Address: 0x0202DC9C
    // executeState_DieFumi     Address: 0x0202DCA0
    // finalizeState_DieFumi    Address: 0x0202DCA4
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(BossBase, DieFumi)

public:
    // StateID_DieFire          Address: 0x101F09E0
    // initializeState_DieFire  Address: 0x0202BECC
    // executeState_DieFire     Address: 0x0202BEDC
    // finalizeState_DieFire    Address: 0x0202BEEC
    DECLARE_STATE_VIRTUAL_ID_BASE(BossBase, DieFire)
    // StateID_DieSlide         Address: 0x101F0A04
    // initializeState_DieSlide Address: 0x0202BEFC
    // executeState_DieSlide    Address: 0x0202BF0C
    // finalizeState_DieSlide   Address: 0x0202BF1C
    DECLARE_STATE_VIRTUAL_ID_BASE(BossBase, DieSlide)
    // StateID_DieShell         Address: 0x101F0A28
    // initializeState_DieShell Address: 0x0202BF2C
    // executeState_DieShell    Address: 0x0202BF3C
    // finalizeState_DieShell   Address: 0x0202BF4C
    DECLARE_STATE_VIRTUAL_ID_BASE(BossBase, DieShell)
    // StateID_DieStar          Address: 0x101F0A4C
    // initializeState_DieStar  Address: 0x0202BF5C
    // executeState_DieStar     Address: 0x0202BF6C
    // finalizeState_DieStar    Address: 0x0202BF7C
    DECLARE_STATE_VIRTUAL_ID_BASE(BossBase, DieStar)
    // StateID_DieQuake         Address: 0x101F0A70
    // initializeState_DieQuake Address: 0x0202BF8C
    // executeState_DieQuake    Address: 0x0202BF9C
    // finalizeState_DieQuake   Address: 0x0202BFAC
    DECLARE_STATE_VIRTUAL_ID_BASE(BossBase, DieQuake)

    virtual void onDemo()
    {
        mIsDemoWait = true;
    }

    virtual void offDemo()
    {
        mIsDemoWait = false;
    }

    virtual void beginAwake()
    {
    }

    // Address: 0x0202BFBC
    virtual void reqBattleEnd();

    virtual void setBattleReady()
    {
    }

    virtual void setDeathInfoIceVanish()
    {
        mIceMgr.removeIce();
        returnStateIce();
        reviveCc();
    }

    virtual bool isAcceptTouchDamage()
    {
        return !mIceMgr.hasIce();
    }

    virtual void updateIceInfo_()
    {
        mIcePos.x = mPos.x;
        mIcePos.y = mPos.y - 2.5f;
        mIcePos.z = mPos.z;

        mIceScale.set(40.0f, 48.0f, 40.0f);
    }

    virtual bool isNoDamage() const
    {
        return false;
    }

    virtual bool isOneDamage() const
    {
        return false;
    }

    virtual bool isTwoDamage() const
    {
        return false;
    }

    virtual bool isDamageSection() const
    {
        return false;
    }

    virtual void calcDamage(s32 damage)
    {
        mLifeHP -= damage;
        if (mLifeHP <= 0)
            mLifeHP = 0;
    }

    virtual s32 getDamageFire() const = 0;
    virtual s32 getDamageFumi() const = 0;
    virtual s32 getDamageHipAttack() const = 0;
    virtual s32 getDamageStar() const = 0;
    virtual s32 getDamagePenguinSlide() const = 0;
    virtual s32 getDamageBlockHit() const = 0;
    virtual s32 getDamageShell() const = 0;
    virtual s32 getDamageQuake() const = 0;

    virtual void tenmetsuReady()
    {
    }

    virtual void tenmetsuProc()
    {
    }

    virtual void tenmetsuFin()
    {
    }

    virtual s32 getTenmetsuTimeFire()
    {
        return 24;
    }

    // Address: Deleted
    virtual s32 getTenmetsuTimeShell()
    {
        return 24;
    }

    virtual s32 getTenmetsuTimeFumi()
    {
        return 24;
    }

    virtual void setBossDamageCoinBonus_(Actor* actor)
    {
        setBossCoinBonus_(actor, mPos, CoinBattleMgr::cBonusType_3);
    }

    virtual void setBossDeadCoinBonus_(Actor* actor)
    {
        setBossCoinBonus_(actor, mPos, CoinBattleMgr::cBonusType_4);
    }

    // Address: 0x0202D120
    virtual void deadAllKill();

    // Address: 0x0202D214
    virtual void fumiProc(Actor*);

    virtual void setFumiDamage(Actor* actor)
    {
    }

    virtual void setFumiDead(Actor* actor)
    {
        changeState(StateID_DieFumi);
    }

    virtual void setFireDamage(Actor* actor)
    {
    }

    virtual void setFireDead(Actor* actor)
    {
        changeState(StateID_DieFire);
    }

    virtual void setHipatkDamage(Actor* actor)
    {
        setFumiDamage(actor);
    }

    virtual void setHipatkDead(Actor* actor)
    {
        setFumiDead(actor);
    }

    virtual void setSlideDamage(Actor* actor)
    {
    }

    virtual void setSlideDead(Actor* actor)
    {
        changeState(StateID_DieSlide);
    }

    virtual void setStarDamage(Actor* actor)
    {
    }

    virtual void setStarDead(Actor* actor)
    {
        changeState(StateID_DieStar);
    }

    virtual void setQuakeDamage()
    {
    }

    virtual void setQuakeDead()
    {
        changeState(StateID_DieQuake);
    }

    virtual void setShellDamage(Actor* actor)
    {
    }

    virtual void setShellDead(Actor* actor)
    {
        changeState(StateID_DieShell);
    }

    virtual void setTouchDamage()
    {
    }

    virtual void setTouchDead()
    {
        setQuakeDead();
    }

    virtual u32 checkTouchDamage()
    {
        return 1;
    }

    virtual void damageProc()
    {
    }

    virtual void deadProc()
    {
        reqBattleEnd();
    }

    virtual bool isFumiInvalid() const
    {
        return false;
    }

    virtual bool isFumiDamageInvalid() const
    {
        return false;
    }

    virtual bool isIceInvalid() const
    {
        return false;
    }

    virtual bool isFireInvalid() const
    {
        return false;
    }

    // Address: Deleted
    virtual bool isSlideInvalid() const
    {
        return true;
    }

    // Address: Deleted
    virtual bool isShellInvalid() const
    {
        return false;
    }

    // Address: Deleted
    virtual bool isStarInvalid() const
    {
        return false;
    }

    virtual void fumiDeadEffect()
    {
    }

    virtual void fumiDamageEffect()
    {
    }

    virtual void hitFireEffect()
    {
    }

    virtual void hitShellEffect()
    {
    }

    virtual void hitQuakeEffect()
    {
    }

    virtual void fumiDamageSE()
    {
        mAudioObj.startSound("SE_BOSS_CMN_STOMPED", mAudioObjSeqVar);
    }

    virtual void fumiDeadSE()
    {
        mAudioObj.startSound("SE_BOSS_CMN_STOMPED_LAST1", mAudioObjSeqVar);
    }

    virtual void starDamageSE()
    {
        mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_STAR_DEF", mAudioObjSeqVar);
    }

    virtual void starDeadSE()
    {
        mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_STAR_LAST", mAudioObjSeqVar);
    }

    virtual void shellDamageSE()
    {
        mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_DEF", mAudioObjSeqVar);
    }

    virtual void shellDeadSE()
    {
        mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_LAST", mAudioObjSeqVar);
    }

    virtual void fireDamageSE()
    {
        if (isDamageSection())
            mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_FIRE_DEF", mAudioObjSeqVar);
        else
            mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_FIRE", mAudioObjSeqVar);
    }

    virtual void fireDeadSE()
    {
        mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_LAST_F_MODE", mAudioObjSeqVar);
        mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_FIRE_LAST", mAudioObjSeqVar);
    }

    virtual void touchDamageSE()
    {
        if (isDamageSection())
            mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_FIRE_DEF", mAudioObjSeqVar, nw::snd::OUTPUT_LINE_MAIN | nw::snd::OUTPUT_LINE_DRC);
        else
            mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_FIRE", mAudioObjSeqVar, nw::snd::OUTPUT_LINE_MAIN | nw::snd::OUTPUT_LINE_DRC);
    }

    virtual void touchDeadSE()
    {
        mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_LAST_F_MODE", mAudioObjSeqVar);
        mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_FIRE_LAST", mAudioObjSeqVar, nw::snd::OUTPUT_LINE_MAIN | nw::snd::OUTPUT_LINE_DRC);
    }

    virtual void quakeDamageSE()
    {
        mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_STAR_DEF", mAudioObjSeqVar);
    }

    virtual void quakeDeadSE()
    {
        mAudioObj.startSound("SE_BOSS_CMN_DAMAGE_LAST_F_MODE", mAudioObjSeqVar);
    }

    virtual void fumiDeadVoice()
    {
    }

    virtual void damageSVoice()
    {
    }

    virtual void damageLVoice()
    {
    }

    virtual void updateAttentionPos()
    {
        mAttentionInfo.getPos().set(
            mPos.x + mCenterOffset.x,
            mPos.y + mCenterOffset.y
        );
    }

    // Address: 0x0202D3BC
    virtual bool hitDrcTouch();

    // Address: 0x0202D3F4
    virtual void initializeDrcTouchCc_();

    virtual void createModel_()
    {
    }

    virtual void calcModel_()
    {
    }

    virtual void setBossLife_()
    {
    }

    virtual void setSectionDamage_()
    {
    }

    virtual bool initialize_()
    {
        return true;
    }

protected:
    // Address: 0x0202D030
    void setBossDamageScore_(Actor*, const sead::Vector3f&, ScoreMgr::ScoreType);
    // Address: 0x0202D094
    void setBossDeadScore_(Actor*, const sead::Vector3f&, ScoreMgr::ScoreType);
    // Address: 0x0202D0F8
    void setBossCoinBonus_(Actor* actor, const sead::Vector3f& pos, CoinBattleMgr::BonusType type) const;

    // Address: 0x0202D398
    void startBGM()
    {
        BossDemo* demo = ActorSubMgr::instance()->getCurBossDemo();
        if (demo != nullptr) {
            demo->startBGM();
        }
    }

    void stopBGM()
    {
        BossDemo* demo = ActorSubMgr::instance()->getCurBossDemo();
        if (demo != nullptr)
        {
            demo->stopBGM();
        }
    }

protected:
    s32                         mLifeHP;
    s32                         _1884;                      // Supposedly the number of fireball hits required to take damage
    s32                         _1888;                      // Unknown counter
    bool                        mIsShock;                   // Is currently shocked from a quake
    bool                        mIsDemoWait;
    sead::SafeArray<
        s32,
        cPlayerNum
    >                           _1890;
    GameAudio::AudioObjctEmy    mAudioObj;
    s16                         mAudioObjSeqVar;
    AttentionInfo               mAttentionInfo;
    EnemyBoyonMgr                mBoyonMgr;
    Collision         mCollisionDrcTouch;
    BossDrcTouchCallBack        mDrcTouchCallback;
    sead::Vector3f              mIcePos;
    sead::Vector3f              mIceScale;
    sead::Vector3f              mPos_PreIce;
    sead::Vector3f              mSpeed_PreIce;
    f32                         mGravity_PreIce;
    f32                         mPow_PreIce;
    u32                         mStateTimer_PreIce;
    u32                         mStateSubTimer_PreIce;
};
static_assert(sizeof(BossBase) == 0x1B78, "BossBase size mismatch");
