#pragma once

#include <enemy/KuriboBase.h>
#include <graphics/InterpolateAnimModel.h>
#include <graphics/SkeletalAnimation.h>

class BalloonHangingActor;

/*
Kuribo::bgLineCheck()

Kuribo::checkDropBg_()

Kuribo::initializeState_Jump()
Kuribo::finalizeState_Jump()
Kuribo::executeState_Jump()

Kuribo::cKuriboFoot
Kuribo::cKuriboHead
Kuribo::cKuriboWall
Kuribo::cWalkSpeed
Kuribo::cSpeedXTbl
Kuribo::cAppearFreezeTime
*/

// vtbl Address: 0x10090E2C
class Kuribo : public KuriboBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA150
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA14C
    SEAD_RTTI_OVERRIDE(Kuribo, KuriboBase)

protected:
    enum KakiboAnmID
    {
        cKakiboAnmID_Walk = 0,
        cKakiboAnmID_Walk0,
        cKakiboAnmID_Walk1
    };

    enum WakiDir
    {
        cWakiDir_Up = 0,
        cWakiDir_Down,
        cWakiDir_Left,
        cWakiDir_Right,
        cWakiDir_Num
    };
    static_assert(sizeof(WakiDir) == 4);
    static_assert(cWakiDir_Num == 4);

public:
    // Address: 0x102045F0
    static const sead::SafeString cModelName[cModelType_Num];

public:
    // Address: 0x023D60C8
    Kuribo(const ActorCreateParameter& param);
    // Address: 0x023DADB4
    ~Kuribo() override { }

    // Address: 0x023D66F0
    void initialize() override;
    // Address: 0x023D6F18
    void kuriboLastExecute() override;
    // Address: 0x023D6F64
    void drawModel() override;

    // Address: 0x023D6F74
    Result destroy() override;

public:
    void beginFunsui() override
    {
        mBlendModel->getCurSklAnim()->getFrameControl().setRate(3.0f);
        mPreFunsuiSpeedX = mSpeed.x;
        mSpeed.set(0.0f, 0.0f, 0.0f);
        mIsFunsui = true;
    }

    void endFunsui(f32 speed_y) override
    {
        mBlendModel->getCurSklAnim()->getFrameControl().setRate(2.0f);
        mSpeed.x = mPreFunsuiSpeedX;
        mIsFunsui = false;
    }

    bool isFunsui() const override
    {
        return mIsFunsui;
    }

    // Address: 0x023D6FDC
    void setTurnByEnemyHit(Actor* self, Actor* other) override;

    // Address: 0x023D7310
    void setWalkSpeed() override;

    // Address: 0x023D732C
    void setFrozenAnm();

    // Address: 0x023D7798
    bool checkGroundRedTurn();

    // Address: 0x023D7A00
    void down();

    // Address: 0x023D7B58
    void normalVsEnHitCheck(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x023D7BD8
    bool hitCallbackHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x023D7C80
    bool hitCallbackSpin(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x023D7D18
    bool createIceActor() override;

    void setIceAnm() override
    {
    }

    void returnAnmIce() override
    {
    }

    // Address: 0x023D7DAC
    void returnStateIce() override;

    // Address: 0x023D806C
    void cutBalloon(Collision* cc_other) override;

    bool isBalloonState() const override
    {
        return isState(StateID_BalloonWait);
    }

    bool isBornSplit() const override
    {
        return mKuriboType == 4 || mKuriboType == 5;
    }

    bool isOldStateJump() const override
    {
        return isOldState(StateID_Jump);
    }

    bool isWakidashi_() const override
    {
        return isState(StateID_AutoWalk) ||
               isState(StateID_Down);
    }

    // Address: 0x023D8170
    void actorDrcTouch_() override;
    // Address: 0x023D82B0
    void adjustDrcCcSize_() override;
    // Address: 0x023D82DC
    void doTouchAction_() override;

    void changeWalkState_() override
    {
        if (!mIsKakibo)
            changeState(StateID_Walk);
        else
            changeState(StateID_RedWalk);
    }

    // Address: 0x023D6580
    void createModel();

public:
    // StateID_RedWalk              Address: 0x10204644
    // initializeState_RedWalk      Address: 0x023D839C
    // executeState_RedWalk         Address: 0x023D8428
    // finalizeState_RedWalk        Address: 0x023DAD90
    DECLARE_STATE_ID(Kuribo, RedWalk)
    // StateID_RedTurn              Address: 0x10204664
    // initializeState_RedTurn      Address: 0x023D86BC
    // executeState_RedTurn         Address: 0x023D86D8
    // finalizeState_RedTurn        Address: 0x023DAD94
    DECLARE_STATE_ID(Kuribo, RedTurn)

    // StateID_Jump                 Address: 0x102047D4
    // initializeState_Jump         Address: 0x023D88C4
    // executeState_Jump            Address: 0x023D8910
    // finalizeState_Jump           Address: 0x023DAD98
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(Kuribo, Jump)

    // StateID_Down                 Address: 0x10204684
    // initializeState_Down         Address: 0x023D8914
    // executeState_Down            Address: 0x023D8948
    // finalizeState_Down           Address: 0x023DAD9C
    DECLARE_STATE_ID(Kuribo, Down)
    // StateID_AutoWalk             Address: 0x102046A4
    // initializeState_AutoWalk     Address: 0x023D89B0
    // executeState_AutoWalk        Address: 0x023D8B14
    // finalizeState_AutoWalk       Address: 0x023DADA0
    DECLARE_STATE_ID(Kuribo, AutoWalk)
    // StateID_Doka_Down            Address: 0x102046C4
    // initializeState_DokanDown    Address: 0x023D8D84
    // executeState_DokanDown       Address: 0x023D8DD0
    // finalizeState_DokanDown      Address: 0x023DADA4
    DECLARE_STATE_ID(Kuribo, DokanDown)
    // StateID_BlockAppear          Address: 0x102046E4
    // initializeState_BlockAppear  Address: 0x023D8E78
    // executeState_BlockAppear     Address: 0x023D8F0C
    // finalizeState_BlockAppear    Address: 0x023D8F48
    DECLARE_STATE_ID(Kuribo, BlockAppear)
    // StateID_BornSplit1           Address: 0x10204704
    // initializeState_BornSplit1   Address: 0x023D8FF4
    // executeState_BornSplit1      Address: 0x023D9488
    // finalizeState_BornSplit1     Address: 0x023D948C
    DECLARE_STATE_ID(Kuribo, BornSplit1)
    // StateID_BornSplit2           Address: 0x10204724
    // initializeState_BornSplit2   Address: 0x023D9498
    // executeState_BornSplit2      Address: 0x023D9224
    // finalizeState_BornSplit2     Address: 0x023D9734
    DECLARE_STATE_ID(Kuribo, BornSplit2)
    // StateID_EatOutReady          Address: 0x10204744
    // initializeState_EatOutReady  Address: 0x023D9740
    // executeState_EatOutReady     Address: 0x023D97D4
    // finalizeState_EatOutReady    Address: 0x023DADA8
    DECLARE_STATE_ID(Kuribo, EatOutReady)
    // StateID_BalloonWait          Address: 0x10204764
    // initializeState_BalloonWait  Address: 0x023D98D4
    // executeState_BalloonWait     Address: 0x023D9970
    // finalizeState_BalloonWait    Address: 0x023DADAC
    DECLARE_STATE_ID(Kuribo, BalloonWait)
    // StateID_KameckIcicle         Address: 0x10204784
    // initializeState_KameckIcicle Address: 0x023D9A40
    // executeState_KameckIcicle    Address: 0x023DADB0
    // finalizeState_KameckIcicle   Address: 0x023D9AA0
    DECLARE_STATE_ID(Kuribo, KameckIcicle)

protected:
    /**
     * @par Address: 0x023D61A4
     * @param anm_id See @c Kuribo::KakiboAnmID
     */
    void setKakiAnim_(KakiboAnmID anm_id);

    // Address: 0x023D6634
    bool checkGround_();

    // Address: 0x023D7434
    bool checkFrontGroundBg_(f32 check_dist);

    // Address: 0x023D7584
    bool checkTurnAnimStart_();

    void calcKakiboHa_()
    {
        if (mKakiboBgmHoldTimer != 0)
        {
            mKakiboBgmHoldTimer--;
            mKakiboHaAngleZ = 0x15555555; // 30 degrees
            mKakiboHaScale = 1.2f;
        }
        else
        {
            Angle angle = mKakiboHaAngleZ;
            angle.chaseConstant(0, 0x2222222); // 3 degrees per frame
            mKakiboHaAngleZ = angle;
            sead::Mathf::chase(&mKakiboHaScale, 1.0f, 0.02f);
        }
    }

protected:
    /**
    * @brief 0.5f, -0.5f
    * @par Address: 0x102047A4
    */
    static const f32 cWalkSpeed[cDir_NumX];

    static f32 getWalkSpeed()
    {
        return 0.5f;
    }

protected:
    BgCollisionData                 mBgCollisionFoot;
    u8                              mKuriboType;
    u8                              mKakiboAnm;
    u8                              _1a96;
    u8                              _1a97;
    bool                            mIsRedWalk1;
    sead::Vector3f                  mWakiTargetPos;
    WakiDir                         mWakiDir;
    s32                             mKakiboBgmHoldTimer;
    bool                            mIsFunsui;
    f32                             mPreFunsuiSpeedX;
    f32                             mGroundDistance;    // When Kuribo is set to spawn on ground
    BalloonHangingActor*            mBalloon;
    UniqueID                        mBalloonID;
};
static_assert(sizeof(Kuribo) == 0x1AC8, "Kuribo size mismatch");
