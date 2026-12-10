#pragma once

#include <actor/ActorBase.h>
#include <math/seadBoundBox.h>
#include <utility/Angle3.h>

/*
CourseSelectActor::setDirection_(sead::Vector3<float> const&)
CourseSelectActor::setDirectionX_(sead::Vector3<float> const&)
CourseSelectActor::rotDirectionY_(int, bool)
CourseSelectActor::rotDirectionX_(int, bool)
CourseSelectActor::checkArriveTargetXYZ_(sead::Vector3<float> const&, sead::Vector3<float> const&)
CourseSelectActor::checkArriveTargetXZ_(sead::Vector3<float> const&, sead::Vector3<float> const&)
CourseSelectActor::initJumpParam_(sead::Vector3<float> const&, sead::Vector3<float> const&, int, float, float)
CourseSelectActor::initJumpParam2_(sead::Vector3<float> const&, sead::Vector3<float> const&, int, float, float)
CourseSelectActor::initJumpBase_(sead::Vector3<float> const&, int, float)
CourseSelectActor::initJumpBase2_(sead::Vector3<float> const&, int, float)
CourseSelectActor::initJumpBase3_(sead::Vector3<float> const&, float, float)
CourseSelectActor::setDefaultGravity_()
CourseSelectActor::calcSpeedMove_()
CourseSelectActor::calcSpeedMoveXZ_()
CourseSelectActor::getGroundPosYCore_(sead::Vector3<float> const&, sead::Vector3<float> const&, CourseSelectInfo::Dir) const
CourseSelectActor::crrPosSimple_(CourseSelectInfo::Dir, float)
CourseSelectActor::clearSpeedAll_()
CourseSelectActor::adjustHeightBase_(sead::Vector3<float> const&, sead::Vector3<float> const&, CourseSelectInfo::Dir)
CourseSelectActor::setDefaultMaxFallSpeed_()
CourseSelectActor::setCullRadius_(Model const*)
CourseSelectActor::getToPlayerAngleY()
*/

// vtbl Address: 0x10042DBC
class CourseSelectActor : public ActorBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA3CC
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA3C8
    SEAD_RTTI_OVERRIDE(CourseSelectActor, ActorBase)

public:
    // Address: 0x021B2310
    CourseSelectActor(const ActorCreateParameter& param);
    // Address: 0x021B35A4
    ~CourseSelectActor() override { }
    
    // Address: 0x021B2528
    bool preExecute() override;
    
    // Address: 0x021B2658
    bool preDraw() override;

public:
    sead::Vector3f& getPos()
    {
        return mPos;
    }

    const sead::Vector3f& getPos() const
    {
        return mPos;
    }

    sead::Vector3f& getScale()
    {
        return mScale;
    }

    const sead::Vector3f& getScale() const
    {
        return mScale;
    }

    Angle3& getAngle()
    {
        return mAngle;
    }

    const Angle3& getAngle() const
    {
        return mAngle;
    }

protected:
    // Address: 0x021B2FD0
    bool calcJumpBase_();

protected:
    sead::Vector3f mPos;    // Inited to param.position
    sead::Vector3f mPos2;   // Inited to param.position
    sead::Vector3f _68;     // Inited to 0.0, 0.0, 0.0
    sead::Vector3f _74;     // Inited to 0.0, 0.0, 0.0
    sead::Vector3f mScale;  // Inited to 1.0, 1.0, 1.0
    sead::Vector3f _8c;
    sead::Vector3f _98;
    sead::Vector3f _a4;
    Angle3 mAngle;          // Inited to { 0, param.rotation, 0 }
    u32 _bc;                // Inited to 0
    u32 mAngleY;            // Inited to param.rotation
    u32 _c4;                // Inited to 0
    sead::BoundBox2f _c8;   // Inited to { 0.0, -7.0,
                            //            -40.0, 0.0 }
    u8 _d8;                 // Inited to 0
};

static_assert(sizeof(CourseSelectActor) == 0xDC, "CourseSelectActor size mismatch");
