#pragma once

#include <enemy/Enemy.h>

/*
LargeKuriboBase::isInSplit() const
LargeKuriboBase::cTurnSpeed
LargeKuriboBase::cMaxSpeedX
LargeKuriboBase::cMaxSpeedY
LargeKuriboBase::~LargeKuriboBase()
LargeKuriboBase::hitCallbackSpin(Collision*, Collision*)
LargeKuriboBase::hitCallbackPenguinSlide(Collision*, Collision*)
LargeKuriboBase::setTurnByEnemyHit_()
LargeKuriboBase::isBorn() const
LargeKuriboBase::checkDerivedRuntimeTypeInfoStatic(sead::RuntimeTypeInfo::Interface const*)
LargeKuriboBase::LargeKuriboBase(ActorCreateParameter const&)
LargeKuriboBase::LargeKuriboBase(ActorCreateParameter const&)
LargeKuriboBase::create()
LargeKuriboBase::createModel_()
LargeKuriboBase::setBoyonFunc_(void (LargeKuriboBase::*)())
LargeKuriboBase::procNonBoyon_()
LargeKuriboBase::calcModel_()
LargeKuriboBase::execute()
LargeKuriboBase::setDeathInfoHasami_()
LargeKuriboBase::updateByOther()
LargeKuriboBase::calcBoyonFunc_()
LargeKuriboBase::calcJnt_()
LargeKuriboBase::draw()
LargeKuriboBase::destroy()
LargeKuriboBase::setAnim_(sead::SafeStringBase<char> const&, FrameControl::PlayMode, float)
LargeKuriboBase::setTexAnim_(sead::SafeStringBase<char> const&, FrameControl::PlayMode)
LargeKuriboBase::setClrAnim_(sead::SafeStringBase<char> const&, FrameControl::PlayMode)
LargeKuriboBase::normalVsPlHitCheck(Collision*, Collision*)
LargeKuriboBase::normalVsYoshiHitCheck(Collision*, Collision*)
LargeKuriboBase::normalVsEnHitCheck(Collision*, Collision*)
LargeKuriboBase::hitCallbackHipAttk(Collision*, Collision*)
LargeKuriboBase::hitCallbackSlip(Collision*, Collision*)
LargeKuriboBase::hitCallbackYoshiHipAttk(Collision*, Collision*)
LargeKuriboBase::hitCallbackFire(Collision*, Collision*)
LargeKuriboBase::procFireBoyon_()
LargeKuriboBase::blockHitInit()
LargeKuriboBase::hitYoshiEat(Collision*, Collision*)
LargeKuriboBase::normalVsChibiHitCheck(Collision*, Collision*)
LargeKuriboBase::setTurnByPlayerHit_(Actor*)
LargeKuriboBase::setDamage(Collision*, Collision*)
LargeKuriboBase::fumiJumpSet(PlayerBase*) const
LargeKuriboBase::attachPress_()
LargeKuriboBase::calcYoshiTongueTipPos_()
LargeKuriboBase::isMiddle_() const
LargeKuriboBase::procPressBoyon_()
LargeKuriboBase::checkWalkEffectArea_(sead::Vector3<float> const&)
LargeKuriboBase::actorDrcTouch_()
LargeKuriboBase::reviveCc()
LargeKuriboBase::removeCc()
LargeKuriboBase::initializeState_NoDisp()
LargeKuriboBase::finalizeState_NoDisp()
LargeKuriboBase::executeState_NoDisp()
LargeKuriboBase::initializeState_Walk()
LargeKuriboBase::finalizeState_Walk()
LargeKuriboBase::executeState_Walk()
LargeKuriboBase::initializeState_Turn()
LargeKuriboBase::finalizeState_Turn()
LargeKuriboBase::executeState_Turn()
LargeKuriboBase::initializeState_Press()
LargeKuriboBase::finalizeState_Press()
LargeKuriboBase::executeState_Press()
LargeKuriboBase::initializeState_Split()
LargeKuriboBase::finalizeState_Split()
LargeKuriboBase::executeState_Split()
LargeKuriboBase::initializeState_HipSplit()
LargeKuriboBase::finalizeState_HipSplit()
LargeKuriboBase::executeState_HipSplit()
LargeKuriboBase::initializeState_HitYoshiEat()
LargeKuriboBase::finalizeState_HitYoshiEat()
LargeKuriboBase::executeState_HitYoshiEat()
LargeKuriboBase::initializeState_TouchJump()
LargeKuriboBase::finalizeState_TouchJump()
LargeKuriboBase::executeState_TouchJump()
LargeKuriboBase::initializeState_DieFall()
LargeKuriboBase::finalizeState_DieFall()
LargeKuriboBase::executeState_DieFall()
LargeKuriboBase::LargeKuriboDrcTouchCallBack::startTouchCollision(Collision*, sead::Vector2<float> const&)
LargeKuriboBase::checkDerivedRuntimeTypeInfo(sead::RuntimeTypeInfo::Interface const*) const
LargeKuriboBase::getRuntimeTypeInfo() const
LargeKuriboBase::~LargeKuriboBase()
LargeKuriboBase::initialize_()
LargeKuriboBase::setWalkSpeed_()
LargeKuriboBase::setWalkAnim_()
LargeKuriboBase::setPressSpeed_()
LargeKuriboBase::split_()
LargeKuriboBase::hipSplit_()
LargeKuriboBase::hitFireSE_()
LargeKuriboBase::splitSE_(short)
LargeKuriboBase::hipSplitSE_()
LargeKuriboBase::setWalkEffect_()
LargeKuriboBase::setSplitEffect_()
LargeKuriboBase::setHipSplitEffect_()
LargeKuriboBase::setLandOnEffect_()
LargeKuriboBase::isAliveChild_()
LargeKuriboBase::onMapLargeKuriboDeath_()
LargeKuriboBase::setJumpSpeed_()
*/

class LargeKuriboBase : public Enemy
{
public:
    u32 _1880[(0x1B08 - 0x1880) / sizeof(u32)];
};
static_assert(sizeof(LargeKuriboBase) == 0x1B08, "LargeKuriboBase size mismatch");
