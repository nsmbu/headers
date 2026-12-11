#pragma once

#include <enemy/KuriboBase.h>

/*
PataKuribo::cKuriboFoot
PataKuribo::cKuriboHead
PataKuribo::cKuriboWall
PataKuribo::cSpeedXTbl
PataKuribo::cSpeedLostXTbl

PataKuribo::createModel_()
PataKuribo::createOtherModel_()
PataKuribo::calcModel_()
PataKuribo::lostWing_()
PataKuribo::setWalkSpeed()

*/

// vtbl Address: 0x10098FC0
class PataKuribo : public KuriboBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EAB10
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EAB84
    SEAD_RTTI_OVERRIDE(PataKuribo, KuriboBase)

public:
    // Address: 0x0240A0B4
    PataKuribo(const ActorCreateParameter& param);
    // Address: 0x0240BCB4
    ~PataKuribo() override { }

    // Address: 0x0240AD78
    bool createIceActor() override;
    // Address: 0x0240AF2C
    void returnStateIce() override;
    // Address: 0x0240A264
    bool hitCallbackSpin(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x0240A1F8
    bool hitCallbackHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x0240A2D0
    bool hitCallbackYoshiHipAttk(Collision* cc_self, Collision* cc_other) override;
    // Address: 0x0240A17C
    bool hitCallbackIce(Collision* cc_self, Collision* cc_other) override;

    // Address: 0x0240ABEC
    void initialize() override;
    // Address: 0x0240AD74
    void kuriboLastExecute() override;
    // Address: 0x0240B0F8
    void drawModel() override;
    // Address: 0x0240A33C
    void setTurnByEnemyHit(Actor* actor_self, Actor* actor_other) override;
    // Address: 0x0240A798
    void setTurnByPlayerHit(Actor*) override;
    // Address: 0x0240AD50
    void setWalkSpeed() override;
    // Address: 0x0240A8D8
    void reactFumiProc(const Actor&) override;
    // Address: 0x0240A968
    void reactSpinFumiProc(const Actor& player) override;
    // Address: 0x0240A9C4
    void reactYoshiFumiProc(const Actor& yoshi) override;
    // Address: 0x0240B150
    void actorDrcTouch_() override;
    // Address: 0x0240BC94
    void changeWalkState_() override
    {
        changeState(StateID_Walk);
    }

    // StateID_PataWalk            Address: 0x1020592C
    // initializeState_PataWalk    Address: 0x0240B2D0
    // executeState_PataWalk       Address: 0x0240B404
    // finalizeState_PataWalk      Address: 0x0240BCAC
    DECLARE_STATE_ID(PataKuribo, PataWalk)
    // StateID_PataTurn            Address: 0x1020594C
    // initializeState_PataTurn    Address: 0x0240B5DC
    // executeState_PataTurn       Address: 0x0240B61C
    // finalizeState_PataTurn      Address: 0x0240BCB0
    DECLARE_STATE_ID(PataKuribo, PataTurn)

protected:
    InterpolateAnimModel*   mBlendModelWing;
    sead::Vector3f          mWingRootPos;
    u8                      _1a98;
    u8                      _1a99;
    u8                      _1a9a;
    bool                    mHasWing;
    bool                    mIsNotStartInWalkAnm;
};
static_assert(sizeof(PataKuribo) == 0x1AA0, "PataKuribo size mismatch");
