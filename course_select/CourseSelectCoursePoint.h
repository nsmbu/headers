#pragma once

#include <course_select/CourseSelectObjActor.h>
#include <effect/EffectBase.h>
#include <graphics/AnimModel.h>

/*
CourseSelectCoursePoint::StartCoursePointAnm()
*/

// vtbl Address: 0x10044418
class CourseSelectCoursePoint : public CourseSelectObjActor
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA450
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA44C
    SEAD_RTTI_OVERRIDE(CourseSelectDemoActor, CourseSelectActor);

public:
    enum AnimType
    {
        cAnimType_Clear         = 0,
        cAnimType_Help          = 1,
        cAnimType_Open          = 2,
        cAnimType_Appear        = 3,
        cAnimType_AppearBlack   = 4
    };

public:
    // Address: 0x021C9900
    CourseSelectCoursePoint(const ActorCreateParameter& param);
    // Address: 0x021CC17C
    ~CourseSelectCoursePoint() override;

    // Address: 0x021CB390
    Result create() override;

    // Address: 0x021CB3D4
    bool execute() override;

    // Address: 0x021CB478
    bool draw() override;

    // Address: 0x021CBA60
    void executeEventCut_() override;

public:
    AnimModel* getNodeModel() const
    {
        return mNodeModel;
    }

    AnimModel* getRingModel() const
    {
        return mRingModel;
    }

    AnimModel* getStarCoinModel() const
    {
        return mStarCoinModel;
    }

    ShaderParamAnimation* getColorAnm() const
    {
        return mColorAnm;
    }

    AnimType getAnimType() const
    {
        return mAnimType;
    }

    const sead::SafeString& getName() const
    {
        return mName;
    }

    /**
     * @param anim See @c CourseSelectCoursePoint::AnimType
     * @par Address: 0x021C9E0C
     */
    void setAnm(s32 anim, f32 = 1.0f);

protected:
    // Address: 0x021C9F20
    void createModel_();

    // Address: 0x021C9CA8
    void calc_();

    // Address: 0x021C9A84
    void createCheckTeresa_();

    // Address: 0x21C9C1C
    void createW9StarCoin_(bool);

protected:
    AnimModel* mNodeModel;
    AnimModel* mRingModel;
    AnimModel* mStarCoinModel;
    u32 _118;
    u32 _11c;
    u32 _120;
    ShaderParamAnimation* mColorAnm;
    f32 _128;
    f32 _12c;
    f32 _130;
    AnimType mAnimType;
    f32 _138;
    u32 _13c;
    f32 _140;
    f32 _144;
    u32 _148;
    sead::FixedSafeString<5> mName;
    EffectBase mEffect;
    u8 _1a0;
    u8 _1a1;
    u8 _1a2;
    u8 _1a3;
};
static_assert(sizeof(CourseSelectCoursePoint) == 0x1A4, "CourseSelectCoursePoint size mismatch");
