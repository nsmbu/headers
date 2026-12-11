#pragma once

#include <course_select/CourseSelectActor.h>
#include <system/SaveMgr.h>

/*
CourseSelectDemoActor::isCast_() const
CourseSelectDemoActor::isMainCast_() const
CourseSelectDemoActor::initScalingParam_(int, float, float)
CourseSelectDemoActor::calcScaling_()
CourseSelectDemoActor::initDemoJumpBase_(sead::Vector3<float> const&, int, int, float, int, float, float, sead::Vector3<float> const&)
CourseSelectDemoActor::initDemoJumpBase3_(sead::Vector3<float> const&, int, int, int, float, float, float, sead::Vector3<float> const&)
CourseSelectDemoActor::initDemoJumpBaseSimple_(sead::Vector3<float> const&, CourseSelectActorParameter::JumpDemo_Param_t const*, sead::Vector3<float> const&)
CourseSelectDemoActor::procDemoJumpBase_()
CourseSelectDemoActor::getGroundPosY_(MapPos const&, MapPos const&) const
CourseSelectDemoActor::executeEvent_()
CourseSelectDemoActor::isDemoCurrent_(CutName const*, int) const
CourseSelectDemoActor::getDirection_(sead::Vector3<float> const&) const
CourseSelectDemoActor::setDirection_(sead::Vector3<float> const&)
CourseSelectDemoActor::orderEvent_(EventName, UniqueID) const
CourseSelectDemoActor::orderEvent2_(EventName, UniqueID, UniqueID) const
CourseSelectDemoActor::checkIsInCurrentScene() const
*/

// vtbl Address: 0x10044AE0
class CourseSelectDemoActor : public CourseSelectActor
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA3D0
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA3F4
    SEAD_RTTI_OVERRIDE(CourseSelectDemoActor, CourseSelectActor);

public:
    struct Location
    {
        s32 world_no;        ///< 0-indexed.
        s32 sub_world_no;    ///< Per-world worldmap sections. Used for W5 Haunted section, W8 and W9.
        s32 point_idx;       ///< 0-indexed.
    };
    static_assert(sizeof(Location) == 0xC, "CourseSelectDemoActor::Location size mismatch");

public:
    // Address: 0x021D4CB4
    CourseSelectDemoActor(const ActorCreateParameter& param);
    // Address: 0x021D5838
    ~CourseSelectDemoActor() override;

    Result create() override = 0;

    // Address: 0x021D4D60
    bool preExecute() override;

    bool execute() override = 0;

    bool preDraw() override = 0;

    // Address: 0x021D5948
    virtual bool isCutEnd() const;
    // Address: 0x021D5950
    virtual void onCutEnd();
    // Address: 0x021D595C
    virtual void offCutEnd();
    // Address: 0x021D5968
    virtual void executeEventCut_();

public:
    const Location& getLocation() const
    {
        return mLocation;
    }

    u32 getCourseNo() const
    {
        return mCourseNo;
    }

protected:
    sead::Vector3f _dc;
    u32 _e8;
    u32 _ec;
    Location mLocation;
    u32 mCourseNo;
    u32 _100;
    bool _104;
};
static_assert(sizeof(CourseSelectDemoActor) == 0x108, "CourseSelectDemoActor size mismatch");
