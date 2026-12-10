#pragma once

#include <course_select/CourseSelectDemoActor.h>

/*
CourseSelectObjActor::GetNowPointName()
CourseSelectObjActor::GetCurrentPlayResultStatus()
CourseSelectObjActor::IsCourseClear()
CourseSelectObjActor::IsCourseClearNotOtehon()
CourseSelectObjActor::IsCourseClearOmoteNotOtehon()
CourseSelectObjActor::IsCourseClearUraNotOtehon()
CourseSelectObjActor::IsCourseClearOtehon()
*/

// vtbl Address: 0x10048168
class CourseSelectObjActor : public CourseSelectDemoActor
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA3D8
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA3E4
    SEAD_RTTI_OVERRIDE(CourseSelectDemoActor, CourseSelectActor);

protected:
    // Address: 0x02201C04
    CourseSelectObjActor(const ActorCreateParameter& param);
    // Address: 0x02201D08
    ~CourseSelectObjActor() override { }

    // Address: Deleted
    virtual void SetStart() { }
    // Address: Deleted
    virtual bool IsEndAppear() { return false; }

protected:
    s32 _108;
};
static_assert(sizeof(CourseSelectObjActor) == 0x10C, "CourseSelectObjActor size mismatch");
