#pragma once

#include <heap/seadDisposer.h>


/*
WorldMgr::reset()
WorldMgr::prepare(sead::Heap*)
WorldMgr::onCourseChange()
WorldMgr::onAreaChange()

WorldMgr::getCourseFileName(sead::BufferedSafeStringBase<char>*, unsigned char, unsigned char)
WorldMgr::getWorldNoFromPointName(sead::SafeStringBase<char> const&)
WorldMgr::getWorldNoRealFromPointName(sead::SafeStringBase<char> const&, WorldMgr::KinokoHouseType)
WorldMgr::getCourseNoFromPointName(sead::SafeStringBase<char> const&)
WorldMgr::getCourseNoRealFromPointName(sead::SafeStringBase<char> const&, WorldMgr::KinokoHouseType)
WorldMgr::makePointName(sead::BufferedSafeStringBase<char>*, WorldMgr::World, WorldMgr::CourseNumber)
WorldMgr::isStoryWorld(unsigned char)
WorldMgr::isStoryWorld() const
WorldMgr::isCoinBattbleWorld(unsigned char)
WorldMgr::isCoinBattbleWorld() const
WorldMgr::isChallengeWorld(unsigned char)
WorldMgr::isChallengeWorld() const
WorldMgr::isRegularCourse(unsigned char)
WorldMgr::isRegularCourse() const
WorldMgr::isNormalCourse(unsigned char)
WorldMgr::isNormalCourse() const
WorldMgr::isSecretCourse(unsigned char)
WorldMgr::isSecretCourse() const
WorldMgr::isGhostCourse(unsigned char)
WorldMgr::isGhostCourse() const
WorldMgr::isTowerCourse(unsigned char)
WorldMgr::isTowerCourse() const
WorldMgr::isCastleCourse(unsigned char)
WorldMgr::isCastleCourse() const
WorldMgr::isKoopaCastleCourse(unsigned char)
WorldMgr::isKoopaCastleCourse() const
WorldMgr::isKinopioCourse(unsigned char)
WorldMgr::isKinopioCourse(unsigned char, unsigned char)
WorldMgr::isKinopioCourse() const
WorldMgr::isShadowHouseCourse(unsigned char)
WorldMgr::isShadowHouseCourse(unsigned char, unsigned char)
WorldMgr::isShadowHouseCourse() const
WorldMgr::isShortPlayResultCourse(unsigned char)
WorldMgr::isEnemyCourse(unsigned char)
WorldMgr::isEnemyCourse(unsigned char, unsigned char)
WorldMgr::isEnemyCourse() const
WorldMgr::isQuestCourse(unsigned char, unsigned char)
WorldMgr::isQuestCourse() const
WorldMgr::isStaffRollCourse(unsigned char)
WorldMgr::isTitleCourse(unsigned char)
WorldMgr::isAirShipCourse(unsigned char)
WorldMgr::isAirShipCourse() const
WorldMgr::isHiddenCourse(unsigned char, unsigned char)
WorldMgr::isHiddenCourse() const
WorldMgr::isNormalGameCourse() const
WorldMgr::getWorldNormalCourseNum(unsigned char)
WorldMgr::getEnemyCourseNum(unsigned char)
WorldMgr::getKinopioCourseNum(unsigned char)
WorldMgr::getWorldSecretCourseNumber(unsigned char)
WorldMgr::getWorldGohstCourseNum(unsigned char)
WorldMgr::getWorldTowerCourseNum(unsigned char)
WorldMgr::getWorldCastleCourseNum(unsigned char)
WorldMgr::getWorldAirshipCourseNum(unsigned char)
WorldMgr::getWorldRegularCourseNum(unsigned char)
WorldMgr::getWorldGoalNum(unsigned char)
WorldMgr::isShadowHouseWorld(unsigned char)
WorldMgr::getSerialCourseIdImpl_(unsigned char, unsigned char, bool)
WorldMgr::initTitleWorldMgr()
WorldMgr::initStaffRoleWorldMgr()
*/

class WorldMgr
{
    // createInstance()                             Address: 0x024D2884
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D18EC
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024D3F08
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D18F0
    // SingletonDisposer_::vtbl                     Address: 0x100B9AA8
    SEAD_SINGLETON_DISPOSER(WorldMgr)

public:
    enum World
    {
        cWorld_AcornPlains,
        cWorld_LayerCakeDesert,
        cWorld_SparklingWaters,
        cWorld_FrostedGlacier,
        cWorld_SodaJungle,
        cWorld_RockCandyMines,
        cWorld_MeringueClouds,
        cWorld_PeachsCastle,
        cWorld_SuperstarRoad,
        
        cWorld_Num
    };

    enum CourseNumber
    {
        
    };

    enum StartInfo
    {
        
    };

public:
    // Address: 0x024D281C
    WorldMgr();

    u8 getWorldNo() const { return mCourseNow.world_no; }
    u8 getCourseNo() const { return mCourseNow.course_no; }
    u8 getFileNo() const { return mCourseNow.file_no; }
    u8 getNextGotoNo() const { return mCourseNow.next_goto_no; }
    u32 getAreaNo() const { return mCourseNow.area_no; }
    u32 getSceneEnterType() const { return mCourseNow.scene_enter_type; }

    u8 getNextWorldNo() const
    {
        return mCourseNext.world_no;
    }

    u8 getNextCourseNo() const
    {
        return mCourseNext.course_no;
    }

    u8 getNextFileNo() const
    {
        return mCourseNext.file_no;
    }

    u8 getNextNextGotoNo() const
    {
        return mCourseNext.next_goto_no;
    }

    u32 getNextSceneEnterType() const
    {
        return mCourseNext.scene_enter_type;
    }

    // Address: 0x024D293C
    void setNextWorld(u8);
    // Address: 0x024D2954
    void setNextCourse(u8);
    // Address: 0x024D296C
    void setNextFile(u8);
    // Address: 0x024D2984
    void setNextNextGoTo(u8);
    // Address: 0x024D299C
    void setNextStartInfo(StartInfo);

    // Address: 0x024D3910
    bool isShortPlayResultCourse() const;

    // Address: 0x024D3928
    bool isStaffRollCourse() const;

    // Address: 0x024D3940
    bool isTitleCourse() const;

protected:
    struct
    {
        u8  world_no;
        u8  course_no;
        u8  file_no;
        u8  next_goto_no;
        u32 area_no;
        u32 scene_enter_type;
    }   mCourseNow;
    struct
    {
        u8  world_no;
        u8  course_no;
        u8  file_no;
        u8  next_goto_no;
        u32 scene_enter_type;
    }   mCourseNext;
};
static_assert(sizeof(WorldMgr) == 0x24, "WorldMgr size mismatch");
