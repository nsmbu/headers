#pragma once

#include <course_select/CourseSelectParallelExecuter.h>
#include <course_select/MapModel.h>
#include <course_select/WorldMgr.h>

#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>

#include <layer/aglLayer.h>

/*
CourseSelectMapMgr::setTrapAnim_(WorldMgr::World, RouteMgrInfo::TrapStts, bool, float)
CourseSelectMapMgr::calcSimple_()
CourseSelectMapMgr::calcModelPos_(WorldMgr::World, WorldMgr::World)
CourseSelectMapMgr::isExistMaterial_(WorldMgr::World, sead::SafeStringBase<char> const&)

ColorRouteAnimation* CourseSelectMapMgr::getRouteAnim<ColorRouteAnimation>(WorldMgr::World, sead::SafeStringBase<char> const&)
TexSrtRouteAnimation* CourseSelectMapMgr::getRouteAnim<TexSrtRouteAnimation>(WorldMgr::World, sead::SafeStringBase<char> const&)
SkeletalRouteAnimation* CourseSelectMapMgr::getRouteAnim<SkeletalRouteAnimation>(WorldMgr::World, sead::SafeStringBase<char> const&)
MaskRouteAnimation* CourseSelectMapMgr::getRouteAnim<MaskRouteAnimation>(WorldMgr::World, sead::SafeStringBase<char> const&)

CourseSelectMapMgr::initRouteAnimCore_(WorldMgr::World, sead::SafeStringBase<char> const&, bool)
CourseSelectMapMgr::initWarpDokanRouteAnim()
CourseSelectMapMgr::getMapPos(WorldMgr::World, int) const
CourseSelectMapMgr::getNodeWorldMatrix(WorldMgr::World, int, int, sead::Matrix34<float>*) const
CourseSelectMapMgr::startTrapAnim(WorldMgr::World)
CourseSelectMapMgr::isStopTrapAnim(WorldMgr::World)
CourseSelectMapMgr::setW8CloudBGDemoAnim(MapAnimModel::W8CloudAnimType, float, float)
*/

class CourseSelectMapMgr
{
    // createInstance()                             Address: 0x021F55F8
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101CBD38
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x021F761C
    // SingletonDisposer_::sStaticDisposer          Address: 0x101CBD38
    // SingletonDisposer_::vtbl                     Address: 0x10047870
    SEAD_SINGLETON_DISPOSER(CourseSelectMapMgr)

public:
    // Address: 0x021F5548.
    CourseSelectMapMgr();
    // Address: 0x021F5678
    ~CourseSelectMapMgr();

    /**
     * @param sub_world_no The alphabet ordinal, it gets added to 'a'
     * @par Address: 0x021F56CC
     */
    void createMap_(WorldMgr::World world_no, s32 sub_world_no);

    f32 getRouteAnimRate()
    {
        return 1.5f;
    }

    f32 getMaxCastleRouteAnimRate()
    {
        return 4.0f;
    }

    s32 getCastleRouteAnimInterpolateFrame()
    {
        return 120;
    }

    // Address: 0x021F6C14
    void initialize();

    // Address: 0x021F5D20
    void initMapModelPos_();

    // Address: 0x021F62E0
    void initRouteAnim_();

    // Address: 0x021F6FE8
    void calc();

    // Address: 0x021F7114
    void draw(agl::lyr::Layer* layer);

    // Address: 0x021F5800
    void getNodeWorldMatrix(WorldMgr::World world, s32 worldSubLetter, const sead::SafeString& name, sead::Matrix34f* out) const;

    // Address: 0x021F59A8
    void getNodePos(sead::Vector3f* out, WorldMgr::World world, s32 worldSubLetter, const sead::SafeString& name) const;

    // Address: 0x021F7218
    void createMapObj();
 
    const sead::OffsetList<MapModel>& getMapModel(s32 i) const
    {
        return mMapModelLists[i];
    }

protected:
    sead::SafeArray<sead::OffsetList<MapModel>, WorldMgr::cWorld_Num> mMapModelLists;
    u8 _a0;
    CourseSelectParallelExecuter mParallelExecuter;
};
static_assert(sizeof(CourseSelectMapMgr) == 0x40C8, "CourseSelectMapMgr size mismatch");
