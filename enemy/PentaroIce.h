#pragma once

#include <actor/ActorCollision.h>

/*
PentaroIce::PentaroIce(ActorCreateParameter const&)
PentaroIce::create()
PentaroIce::createModel_()
PentaroIce::callBackFoot(ObjBgBase*, BgCollision*)
PentaroIce::callBackHead(ObjBgBase*, BgCollision*)
PentaroIce::callBackWall(ObjBgBase*, BgCollision*, Dir)
PentaroIce::ccCallback(Collision*, Collision*)
PentaroIce::getEffectPos_(sead::Vector2<float>*)
PentaroIce::execute()
PentaroIce::updateAction_()
PentaroIce::calcModel_()
PentaroIce::draw()
PentaroIce::setBreakDie_(Actor const*)
PentaroIce::isHitFireBall_(Actor const*) const
PentaroIce::startMelt_()
PentaroIce::isHitPlayerStar_(Actor const*) const
PentaroIce::updateMelt_()
PentaroIce::setMeltDown_()
PentaroIce::isReactQuake() const
PentaroIce::reactQuake(ActorCollision::QuakeType)
PentaroIce::checkDerivedRuntimeTypeInfo(sead::RuntimeTypeInfo::Interface const*) const
PentaroIce::getRuntimeTypeInfo() const
PentaroIce::~PentaroIce()

PentaroIce::PentaroIceDrcTouchCallBack::startTouchObjBg(ObjBgBase*, sead::Vector2<float> const&)
PentaroIce::PentaroIceDrcTouchCallBack::killTouchObjBg(ObjBgBase*, sead::Vector2<float> const&)

*/

class PentaroIce : public ActorCollision
{
public:
    // Address: 0x02414760
    void setForcedBreak(const Actor* actor);
};
