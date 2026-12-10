#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

/*
CourseSelectConnect::CourseSelectConnectPnt::SetInfo(sead::SafeStringBase<char> const&, WorldMgr::World, int, sead::Vector3<float>&, int)
CourseSelectConnect::setInfo_(CourseSelectCsvData*, Model const*, WorldMgr::World)
CourseSelectConnect::initialize(CourseSelectCsvData*, Model const*, WorldMgr::World)
CourseSelectConnect::setCourseNo_(int)
CourseSelectConnect::calcConnect_(CourseSelectCsvData*)
CourseSelectConnect::initAnimation_(CourseSelectCsvData*)
CourseSelectConnect::GetPointNo(sead::SafeStringBase<char> const&)
CourseSelectConnect::connect_(int, int)
CourseSelectConnect::CourseSelectConnectPnt::GetLink(int) const
CourseSelectConnect::GetCourseNoFromName(sead::SafeStringBase<char> const&)
CourseSelectConnect::GetPoint(sead::SafeStringBase<char> const&)
CourseSelectConnect::GetConnect(sead::SafeStringBase<char> const&, int)
CourseSelectConnect::getPointFromIndex(int)
CourseSelectConnect::GetPointIndexFromPos(sead::Vector3<float>&)
CourseSelectConnect::isCourseClear(sead::SafeStringBase<char> const&)
CourseSelectConnect::GetDir(int, int)
CourseSelectConnect::CourseSelectConnectPnt::GetPointStop(MapPos const&)
*/

class CourseSelectConnect
{
    // createInstance()                             Address: 0x021C824C
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101C9780
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x021C97F0
    // SingletonDisposer_::sStaticDisposer          Address: 0x101C9784
    // SingletonDisposer_::vtbl                     Address: 0x10044138
    SEAD_SINGLETON_DISPOSER(CourseSelectConnect)

public:
    enum
    {
        cPointMax = 256
    };

    class CourseSelectConnectPnt
    {
    public:
        // Address: 0x021C96C4
        CourseSelectConnectPnt();
        // Address: 0x021C97DC
        virtual ~CourseSelectConnectPnt();

        // Address: 0x021C8310
        void init();

    protected:
        sead::FixedSafeString<8> mName;
        u32 _14[6];
        u32 _2c[6];
        sead::Vector3f mPos;
        s32 mWorldNo;
        s32 mSubWorldNo;
        s32 mLevelNo;
        s32 mNodeID;
        u32 _60;
    };
    static_assert(sizeof(CourseSelectConnectPnt) == 0x68, "CourseSelectConnect::CourseSelectConnectPnt size mismatch");

public:
    CourseSelectConnect()
        : mPoint()
    { }

    ~CourseSelectConnect() { }

    // Address: 0x021C9348
    const CourseSelectConnectPnt* GetPoint(const sead::SafeString& point);

protected:
    CourseSelectConnectPnt mPoint[cPointMax];
};
static_assert(sizeof(CourseSelectConnect) == 0x6800, "CourseSelectConnect size mismatch");
