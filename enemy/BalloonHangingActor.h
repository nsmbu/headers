#pragma once

#include <enemy/Enemy.h>
#include <collision/DrcTouchCallBack.h>

// vtbl Address: 0x1005A0F8
class BalloonHangingDrcTouchCollisionCallBack : public DrcTouchCallBack
{
    // Address: 0x022BD6A8
    bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
    // Address: 0x022BEE18
    void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos) override;
};
static_assert(sizeof(BalloonHangingDrcTouchCollisionCallBack) == sizeof(DrcTouchCallBack), "BalloonHangingDrcTouchCollisionCallBack size mismatch");

// vtbl Address: 0x1005A150
class BalloonHangingActor : public Enemy
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA148
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA82C
    SEAD_RTTI_OVERRIDE(BalloonHangingActor, Enemy)

public:
    // Address: 0x022BD5B8
    BalloonHangingActor(const ActorCreateParameter& param);
    ~BalloonHangingActor() override { };

    // Address: 0x022BDDE4
    Result create() override;
    // Address: 0x022BDFA0
    bool execute() override;
    // Address: 0x022BDFE8
    bool draw() override;

    // Address: 0x022BE630
    bool setDrcTouchActorDeath(const sead::Vector2f& pos) override;

    // Address: 0x022BE018
    void normalVsPlHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022BE09C
    void normalVsYoshiHitCheck(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022BE26C
    void normalVsChibiHitCheck(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x022BE284
    bool hitCallbackStar(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022BE32C
    bool hitCallbackSlip(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022BE420
    bool hitCallbackSpin(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022BE144
    bool hitCallbackHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022BE1DC
    bool hitCallbackYoshiHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022BE4CC
    bool hitCallbackPenguinSlide(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022BE4D0
    bool hitCallbackCannon(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022BE554
    bool hitCallbackMusasabiFly(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022BE558
    bool hitCallbackShell(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x022BE308
    bool hitCallbackChibiStar(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x022BEE1C
    void fumiScoreSet(PlayerBase* player) override;
    // Address: 0x022BEE20
    void yoshiFumiScoreSet(PlayerBase* player) override;

    // StateID_DieFall          Address: 0x101FEC34
    // initializeState_DieFall  Address: 0x022BE978
    // executeState_DieFall     Address: 0x022BE97C
    // finalizeState_DieFall    Address: 0x022BEFA8
    DECLARE_STATE_VIRTUAL_ID_OVERRIDE(BalloonHangingActor, DieFall)

    // StateID_UpMove           Address: 0x101FEBE0
    // initializeState_UpMove   Address: 0x022BE7B4
    // executeState_UpMove      Address: 0x022BE858
    // finalizeState_UpMove     Address: 0x022BEFA0
    DECLARE_STATE_ID(BalloonHangingActor, UpMove)

    // StateID_BreakCut         Address: 0x101FEC00
    // initializeState_BreakCut Address: 0x022BE938
    // executeState_BreakCut    Address: 0x022BE96C
    // finalizeState_BreakCut   Address: 0x022BEFA4
    DECLARE_STATE_ID(BalloonHangingActor, BreakCut)

    // Address: 0x022BD7C0
    void createModel();

    // Address: 0x022BD9A8
    void calcModel();

    // Address: 0x022BDAE0
    void getMovePos(sead::Vector2f& out, s32 = 0);

    // Address: 0x022BDAF4
    void createCoinBalloonSet(s32);

    // Address: 0x022BDC54
    void createKuriboBalloonSet();

    // Address: 0x022BE0A0
    void setBreakEffect();

    // Address: 0x022BE744
    void setCutOn();

    bool isDetach() const
    {
        return mIsDetach;
    }

protected:
    u32                                     _1880[(0x18A4 - 0x1880) / sizeof(u32)];
    bool                                    mIsDetach;
    u32                                     _18a8[(0x18B0 - 0x18A4) / sizeof(u32)];
    BalloonHangingDrcTouchCollisionCallBack mDrcTouchCallback;
};
static_assert(sizeof(BalloonHangingActor) == 0x18B0, "BalloonHangingActor size mismatch");
