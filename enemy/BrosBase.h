#pragma once

#include <actor/EatCallback.h>
#include <collision/BgCollisionDrcBlock.h>
#include <collision/DrcTouchCallBack.h>
#include <effect/LevelEffect.h>
#include <enemy/Enemy.h>
#include <enemy/EnemyBoyonMgr.h>
#include <math/seadMatrix.h>
#include <graphics/FrameControl.h>

class InterpolateAnimModel;

// vtbl Address: 0x1005F078
class BrosBase : public Enemy
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA308
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA30C
    SEAD_RTTI_OVERRIDE(BrosBase, Enemy)

public:
    // vtbl Address: 0x1005F6E8
    class BrosBaseDrcTouchCallBack : public DrcTouchCallBack
    {
    public:
        // Address: 0x022DD974
        bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
        // Address: 0x022DDAEC
        void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos) override;
    };
    static_assert(sizeof(BrosBaseDrcTouchCallBack) == sizeof(DrcTouchCallBack));

public:

    // Address: 0x1005F04C
    static const Collision::CollisionData cDrcCollisionData;

    /**
     * @brief 0.1875
     * @par Address: Deleted
     */
    static const f32 smc_FALL_SPEED_Y;

public:
    // Address: 0x022DA0AC
    BrosBase(const ActorCreateParameter& param);

    ~BrosBase() override
    {
    }

    // Address: 0x022DA758
    Result create() override;
    // Address: 0x022DAFE8
    bool execute() override;
    // Address: 0x022DB08C
    bool draw() override;
    // Address: 0x022DE848
    Result destroy() override;

    // Address: 0x022DD66C
    void allEnemyDeathEffSet() override;

    // Address: 0x022DD264
    bool setDamage(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022DD3D8
    bool createIceActor() override;
    // Address: 0x022DD484
    void setIceAnm() override;
    // Address: 0x022DD3C0
    void returnStateIce() override;
    // Address: 0x022DB0C0
    void updateByOther() override;
    // Address: 0x022DB0C4
    void normalVsPlHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022DB210
    void normalVsYoshiHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022DB6A0
    bool hitCallbackStar(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022DB318
    bool hitCallbackSpin(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022DB50C
    bool hitCallbackHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022DB870
    bool hitCallbackIce(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022DB510
    bool hitCallbackYoshiBullet(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022DB954
    bool hitCallbackChibiLight(Collision* cc_self, Collision* cc_other) override;

    // StateID_DieFumi          Address: 0x101FF488
    // initializeState_DieFumi  Address: 0x022DCE14
    // executeState_DieFumi     Address: 0x022DCEA8
    // finalizeState_DieFumi    Address: 0x022DE860
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(BrosBase, DieFumi)
    // StateID_DieFall          Address: 0x101FF4AC
    // initializeState_DieFall  Address: 0x022DCEF4
    // executeState_DieFall     Address: 0x022DCF88
    // finalizeState_DieFall    Address: 0x022DE864
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(BrosBase, DieFall)

public:
    // StateID_Move                 Address: 0x101FF3B0
    // initializeState_Move         Address: 0x022DBE48
    // executeState_Move            Address: 0x022DC000
    // finalizeState_Move           Address: 0x022DE850
    DECLARE_STATE_VIRTUAL_ID_BASE(BrosBase, Move)
    // StateID_Attack               Address: 0x101FF3D4
    // initializeState_Attack       Address: 0x022DC294
    // executeState_Attack          Address: 0x022DC2D4
    // finalizeState_Attack         Address: 0x022DE854
    DECLARE_STATE_VIRTUAL_ID_BASE(BrosBase, Attack)
    // StateID_JumpSt               Address: 0x101FF3F8
    // initializeState_JumpSt       Address: 0x022DC5C8
    // executeState_JumpSt          Address: 0x022DC61C
    // finalizeState_JumpSt         Address: 0x022DE858
    DECLARE_STATE_VIRTUAL_ID_BASE(BrosBase, JumpSt)
    // StateID_Jump                 Address: 0x101FF41C
    // initializeState_Jump         Address: 0x022DC768
    // executeState_Jump            Address: 0x022DC878
    // finalizeState_Jump           Address: 0x022DC928
    DECLARE_STATE_VIRTUAL_ID_BASE(BrosBase, Jump)
    // StateID_JumpEd               Address: 0x101FF440
    // initializeState_JumpEd       Address: 0x022DC934
    // executeState_JumpEd          Address: 0x022DC9AC
    // finalizeState_JumpEd         Address: 0x022DE85C
    DECLARE_STATE_VIRTUAL_ID_BASE(BrosBase, JumpEd)
    // StateID_AirAttack            Address: 0x101FF464
    // initializeState_AirAttack    Address: 0x022DCA88
    // executeState_AirAttack       Address: 0x022DCAD4
    // finalizeState_AirAttack      Address: 0x022DCDFC
    DECLARE_STATE_VIRTUAL_ID_BASE(BrosBase, AirAttack)
    // StateID_LightShock           Address: 0x101FF4D0
    // initializeState_LightShock   Address: 0x022DD000
    // executeState_LightShock      Address: 0x022DD094
    // finalizeState_LightShock     Address: 0x022DD21C
    DECLARE_STATE_VIRTUAL_ID_BASE(BrosBase, LightShock)

public:
    // Address: Deleted
    virtual sead::Vector3f calcShotPos();

    // Address: 0x022DE868
    virtual f32 getCreateWeaponFrm() const
    {
        return 0.0f;
    }

    // Address: 0x022DE874
    virtual f32 getAttackFrm() const
    {
        return 0.0f;
    }

    // Address: 0x022DE880
    virtual void setSpeed()
    {
    }

    // Address: Deleted
    virtual bool checkAtkArea();

    // Address: 0x022DE884
    virtual s32 getColor()
    {
        return -1;
    }

    // Address: 0x022DE88C
    virtual void setAtkTimer()
    {
    }

    // Address: Deleted
    virtual sead::Vector3f getAdjustOffset();

    // Address: 0x022DD500
    virtual void calcMoveDir();

    // Address: 0x022DE890
    virtual void setWeaponPos()
    {
    }

    // Address: 0x022DE894
    virtual void weaponCreate()
    {
    }

    // Address: 0x022DE898
    virtual void weaponAttack()
    {
    }

    // Address: 0x022DE89C
    virtual void setJumpCnt()
    {
    }

    // Address: 0x022DE8A0
    virtual void setJump()
    {
    }

    // Address: 0x022DE8A4
    virtual void beginJump()
    {
        setJump();
        changeState(StateID_AirAttack);
    }

    // Address: 0x022DE8F8
    virtual bool isInvalidBg()
    {
        return false;
    }

    // Address: 0x022DE900
    virtual bool isAttackOK() const
    {
        return true;
    }

    // Address: 0x022DE908
    virtual void beginAttk()
    {
        mRepeatedAttackCount = 1;
        changeState(StateID_Attack);
    }

    // Address: 0x022DD598
    virtual void setAttackAnm();

    // Address: 0x022DE928
    virtual void initMoveCnt()
    {
        mMoveCnt = 0;
    }

    // Address: 0x022DE934
    virtual void initPosLv()
    {
    }

    // Address: 0x022DE938
    virtual void initType()
    {
    }

    // Address: Deleted
    virtual void entryHIO();
    // Address: Deleted
    virtual void removeHIO();

    // Address: 0x022DE93C
    virtual void checkHitHead()
    {
    }

    // Address: 0x022DE940
    virtual void EraseHaveWeapon()
    {
    }

    // Address: 0x022DD768
    virtual bool isAvairableTouchState();

    // Address: 0x022DE944
    virtual void initSensorCollision()
    {
    }

    // Address: 0x022DE948
    virtual void checkSensorCollision()
    {
    }

public:
    // Address: 0x022DA3BC
    void createMdl();
    // Address: 0x022DA5EC
    void calcMdl();
    // Address: 0x022DA2EC
    void calcMdl_();

    // Address: 0x022DAAFC
    void Hasamare();

    // Address: 0x022DAE5C
    void calcJntMtx();

    // Address: 0x022DAF24
    void checkWaterEffect();

    // Address: 0x022DA4D4
    void nodeCallbackTimingA();

    // Address: 0x022DB7D8
    void resetBgCollision();

    // Address: 0x022DBD34
    void setAnm(char* name, FrameControl::PlayMode play_mode, f32 blend_duration);

    // Address: 0x022DBEEC
    bool calcTurnAngle();

    // Address: Deleted
    bool checkMoveRev();

    // Address: 0x022DC780
    void landonEffect();

    // Address: 0x022DBE38
    void setMoveAnm(f32 blend_duration);

    // Address: Deleted
    void dirProc();

    // Address: Deleted
    bool isHitDirWall();

    // Address: 0x022DD5B0
    bool checkAttackAreaOffset(f32 x, f32 y);

    // Address: 0x022DB8E8
    void startLightShock();

    // Address: Deleted
    void actorDrcTouch_();

    // Address: 0x022DD714
    void touchJump();

protected:
    InterpolateAnimModel*       mBlendModel;
    sead::Matrix34f             mBone6Transform;
    sead::Matrix34f             mBone4Transform;
    sead::Matrix34f             mBone0Transform;
    sead::Matrix34f             mBone14Transform;
    sead::Matrix34f             mBone11Transform;
    s32                         mAtkTimer;
    s32                         mJumpCnt;
    s32                         mMoveCnt;
    u32                         _1980;
    u32                         _1984;
    u32                         mRepeatedAttackCount;
    u32                         _198c;
    u32                         _1990;
    f32                         _1994;
    f32                         _1998;
    u32                         _199c;
    u32                         _19a0;
    sead::Vector3f              mStartPos;
    u8                          mMoveDir;
    UniqueID                    mWeaponID;
    bool                        _19b8;
    LevelEffect                 mEffect;
    EatCallback                 mEatCallback;
    u32                         _1a48;
    BgCollisionDrcBlock         mBgCheckEnemy;
    u32                         _2f30;
    u32                         _2f34;
    u8                          _2f38;
    bool                        _2f39;
    Collision                   mCollisionCheck2;
    BrosBaseDrcTouchCallBack    mDrcTouchCallback;
    EnemyBoyonMgr               mBoyonMgr;
    u8                          _3088;
    u8                          _3089;
};
static_assert(sizeof(BrosBase) == 0x3090, "BrosBase size mismatch");
