#pragma once

#include <enemy/LargeKuriboBase.h>

/*
MiddleKuribo::initializeState_Born()
MiddleKuribo::executeState_Born()
MiddleKuribo::finalizeState_Born()
MiddleKuribo::MiddleKuribo(ActorCreateParameter const&)
MiddleKuribo::MiddleKuribo(ActorCreateParameter const&)
MiddleKuribo::initialize_()
MiddleKuribo::normalVsEnHitCheck(Collision*, Collision*)
MiddleKuribo::enemyChibiBubbleHit_(Actor*)
MiddleKuribo::setWalkSpeed_()
MiddleKuribo::setJumpSpeed_()
MiddleKuribo::setWalkAnim_()
MiddleKuribo::split_()
MiddleKuribo::hipSplit_()
MiddleKuribo::createIceActor()
MiddleKuribo::setIceAnm()
MiddleKuribo::returnStateIce()
MiddleKuribo::setWalkEffect_()
MiddleKuribo::setSplitEffect_()
MiddleKuribo::setHipSplitEffect_()
MiddleKuribo::setLandOnEffect_()
MiddleKuribo::waterSplashEffect(sead::Vector3<float> const&)
MiddleKuribo::poisonSplashEffect(sead::Vector3<float> const&)
MiddleKuribo::yoganSplashEffect(sead::Vector3<float> const&)
MiddleKuribo::allEnemyDeathEffSet()
MiddleKuribo::initializeState_Press()
MiddleKuribo::finalizeState_Press()
MiddleKuribo::executeState_Press()
MiddleKuribo::initializeState_HipSplit()
MiddleKuribo::finalizeState_HipSplit()
MiddleKuribo::executeState_HipSplit()
MiddleKuribo::initializeState_HitYoshiEat()
MiddleKuribo::finalizeState_HitYoshiEat()
MiddleKuribo::executeState_HitYoshiEat()
MiddleKuribo::initializeState_DieFall()
MiddleKuribo::finalizeState_DieFall()
MiddleKuribo::executeState_DieFall()
MiddleKuribo::~MiddleKuribo()
MiddleKuribo::checkLavaDamage_(float)
MiddleKuribo::checkPoisonDamage_(float)
MiddleKuribo::setPressSpeed_()
MiddleKuribo::hitFireSE_()
MiddleKuribo::splitSE_(short)
MiddleKuribo::hipSplitSE_()
MiddleKuribo::isBorn() const
MiddleKuribo::setPressSpeed_()::cSpeedX

*/

class MiddleKuribo : public LargeKuriboBase
{
public:
    u32 _1b08;
    u32 _1b0c;
    u32 _1b10;
};
static_assert(sizeof(MiddleKuribo) == 0x1B18, "MiddleKuribo size mismatch");
