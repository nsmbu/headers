#pragma once

#include <actor/Profile.h>
#include <collision/DrcTouchCallBack.h>
#include <enemy/Enemy.h>
#include <enemy/EnemyBoyonMgr.h>
#include <enemy/EnemyChibiEatCallback.h>
#include <enemy/EnemyEatCallback.h>
#include <enemy/MiddleKuribo.h>
#include <graphics/AnimMatrixInterpolate.h>

class InterpolateAnimModelBase;
typedef InterpolateAnimModelBase InterpolateAnimModel;
class ModelRes;
class TexturePatternAnimation;

/*
KuriboBase::cModelName
KuriboBase::cModelAnimName
*/

// vtbl Address: 0x100916DC
class KuriboBase : public Enemy
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA144
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA140
    SEAD_RTTI_OVERRIDE(KuriboBase, Enemy)

protected:
    // vtbl Address: 0x10091CD4
    class KuriboDrcTouchCallBack : public DrcTouchCallBack
    {
    public:
        // Address: 0x023DDBF8
        bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
        // Address: 0x023DDC90
        void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos) override;
    };
    static_assert(sizeof(KuriboDrcTouchCallBack) == sizeof(DrcTouchCallBack), "KuriboBase::KuriboDrcTouchCallBack size mismatch");

    enum ModelType
    {
        cModelType_Normal = 0,
        cModelType_Kakibo = 1,

        cModelType_Num
    };

public:
    // Address: 0x023DAF04
    KuriboBase(const ActorCreateParameter& param);
    // Address: 0x023DE688
    ~KuriboBase() override { }

protected:
    // Address: 0x023DB070
    Result create() override;
    // Address: 0x023DBC70
    bool execute() override;
    // Address: 0x023DBE14
    bool draw() override;
    // Address: 0x023DE5F4
    Result destroy() override;

    // Address: 0x023dE5FC
    void blockHitInit() override
    {
        if (mBlockHitImmune)
            return;

        Enemy::blockHitInit();
    }

public:
    // Address: 0x023DBE44
    void updateByOther() override;

    // Address: 0x023DBE54
    static void checkCollisionCallback(Collision* cc_self, Collision* cc_other);

    // Address: 0x023DBF0C
    void normalVsEnHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023DBFB0
    void normalVsPlHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023DC0C4
    void normalVsYoshiHitCheck(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x023DC1E8
    void hitYoshiEat(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023DC2B4
    bool hitCallbackYoshiHipAttk(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x023DC3B4
    void normalVsChibiHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023DC3C4
    bool hitCallbackChibiMouth(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023DC490
    void enemyChibiBubbleHit_(Actor* awa) override;

    // Address: 0x023DE60C
    virtual void initialize()
    {
    }

    // Address: 0x023DE610
    virtual void kuriboLastExecute()
    {
    }

    // Address: 0x023DE614
    virtual void drawModel()
    {
    }

    // Address: 0x023DE618
    virtual void setTurnByEnemyHit(Actor* self, Actor* other)
    {
    }

    // Address: 0x023DC9B4
    virtual void setTurnByPlayerHit(Actor* player);

    // Address: 0x023DE61C
    virtual void setWalkSpeed()
    {
    }

    // Address: 0x023DE620
    virtual void walkEffect()
    {
    }

    // Address: 0x023DCA88
    virtual void reactFumiProc(const Actor& player);

    // Address: Deleted
    virtual void reactMameFumiProc(const Actor& player)
    {
    }

    // Address: 0x023DE624
    virtual void reactSpinFumiProc(const Actor& player)
    {
        setDeathInfoSpinFumi(player);
    }

    // Address: 0x23DE628
    virtual void reactYoshiFumiProc(const Actor& yoshi)
    {
        if (mParentMiddleKuribo != nullptr)
            mParentMiddleKuribo->_1b0c++;

        setDeathInfoYoshiFumi(yoshi);
    }

    // Address: 0x023DE644
    virtual void cutBalloon(Collision* cc_other)
    {
    }

    // Address: 0x023DE648
    virtual bool isBalloonState() const
    {
        return false;
    }

    // Address: 0x023DE650
    virtual bool isBornSplit() const
    {
        return false;
    }

    // Address: 0x023DE658
    virtual bool isOldStateJump() const
    {
        return false;
    }

    // Address: 0x023DCAC4
    void yoganSplashEffect(const sead::Vector3f& pos) override;

    // StateID_Walk                 Address: 0x10204814
    // initializeState_Walk         Address: 0x023DCB48
    // executeState_Walk            Address: 0x023DCC38
    // finalizeState_Walk           Address: 0x023DE660
    DECLARE_STATE_VIRTUAL_ID_BASE(KuriboBase, Walk)
    // StateID_Turn                 Address: 0x10204838
    // initializeState_Turn         Address: 0x023DCDC4
    // executeState_Turn            Address: 0x023DCE60
    // finalizeState_Turn           Address: 0x023DE664
    DECLARE_STATE_VIRTUAL_ID_BASE(KuriboBase, Turn)
    // StateID_Jump                 Address: 0x1020485C
    // initializeState_Jump         Address: 0x023DCF90
    // executeState_Jump            Address: 0x023DCFE8
    // finalizeState_Jump           Address: 0x023DD288
    DECLARE_STATE_VIRTUAL_ID_BASE(KuriboBase, Jump)
    // StateID_TrplnJump            Address: 0x10204880
    // initializeState_TrplnJump    Address: 0x023DD294
    // executeState_TrplnJump       Address: 0x023DD2D8
    // finalizeState_TrplnJump      Address: 0x023DE668
    DECLARE_STATE_VIRTUAL_ID_BASE(KuriboBase, TrplnJump)

    // StateID_DieOther             Address: 0x102048A4
    // initializeState_DieOther     Address: 0x023DD444
    // executeState_DieOther        Address: 0x023DD620
    // finalizeState_DieOther       Address: 0x023DD63C
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(KuriboBase, DieOther)
    // StateID_DieFall              Address: 0x102048C8
    // initializeState_DieFall      Address: 0x023DD640
    // executeState_DieFall         Address: 0x023DD6D0
    // finalizeState_DieFall        Address: 0x023DD704
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(KuriboBase, DieFall)

    // Address: 0x023DD708
    static InterpolateAnimModel* createKuriboModel(ModelRes* mdl_res, const sead::SafeString& name, bool not_set_walk_anm);

    // Address: 0x023DD7E4
    virtual void setWalkAnm();

    // Address: 0x023DE66C
    virtual bool isWakidashi_() const
    {
        return false;
    }

    // Address: Deleted
    virtual bool isDamageInvalid_()
    {
        return false;
    }

    // Address: 0x023DE674
    virtual bool isBgmSync_() const
    {
        return true;
    }

    // Address: 0x023DE67C
    virtual void actorDrcTouch_()
    {
    }

    // Address: Deleted
    virtual void adjustDrcCcSize_()
    {
    }

    // Address: 0x023DE680
    virtual void doTouchAction_()
    {
    }

    // Address: 0x023DE684
    virtual void changeWalkState_()
    {
    }

    // Address: 0x023DD97C
    void reviveCc() override;
    // Address: 0x023DDA28
    void removeCc() override;

    // Address: 0x023DDAB4
    bool setDamage(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x023DDBA8
    void allEnemyDeathEffSet() override;

protected:
    // Address: 0x023DC4AC
    void calcKuriboModel(/* InterpolateAnimModelEx<2, 1, 0, 0, 0>* */ InterpolateAnimModel* blend_model);

    void calcKuriboModel()
    {
        calcKuriboModel(mBlendModel);
    }

    // Address: 0x023DB42C
    bool checkRyusa_();

    // Address: 0x023DB388
    void setLayerPos_();

    // Address: 0x023DB1F0
    void setCcLine_();

    // Address: 0x023DB4E8
    bool isFoot_();

    // Address: 0x023DB588
    void setRyusaEffect_();

    // Address: 0x023DBA74
    u8 checkUmari_();

    // Address: 0x023DBB48
    void setDeathInfoHasami_();

protected:
    ModelRes*                   mModelRes;
    InterpolateAnimModel*       mBlendModel;
    TexturePatternAnimation*    mTexAnim;
    AnimMatrixInterpolate       mCalcRatio;
    MiddleKuribo*               mParentMiddleKuribo;
    Collision                   mCollisionDrcTouch;
    f32                         mWalkAnmRate;               // Stored, but never read
    f32                         mZOffset;
    f32                         mKakiboHaScale;
    Angle                       mKakiboHaAngleZ;
    bool                        mHasLanded;
    bool                        mForceLanded;               // Controlled externally by Maruta (Floating Log)
    bool                        mAllowDrcTouchInAir;
    bool                        mBlockHitImmune;
    bool                        mIsDrcTouch;
    bool                        mIsKakibo;
    u8                          mModelType;
    s8                          mSubstate;
    bool                        mDisableScreenOutCheck;
    f32                         mEnemyHitRevX;
    EnemyEatCallback            mEatCallback;
    ChibiEatCallback            mChibiEatCallback;
    EnemyBoyonMgr               mBoyonMgr;
    KuriboDrcTouchCallBack      mDrcTouchCallBack;

public:
    static const s32 cTurnSpeed = 0x2000000;

    /**
     * @brief 1.0f
     * @par Address: 0x10091658
     */
    static const f32 cMaxSpeedX;
    /**
     * @brief -4.0f
     * @par Address: 0x1009165C
     */
    static const f32 cMaxSpeedY;

    // Address: 0x10091660
    static const ActorData cActorData;

    // Address: 0x10091684
    static const Collision::CollisionData cCollisionData;
    // Address: 0x100916B0
    static const Collision::CollisionData cDrcCollisionData;
};
static_assert(sizeof(KuriboBase) == 0x1A88, "KuriboBase size mismatch");
