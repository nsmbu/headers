#pragma once

#include <layout/ChangePlayerNum.h>

#include <heap/seadDisposer.h>

class CourseSelectCsvData;

/*
CourseSelectMgr::initializeState_EventStartWait()
CourseSelectMgr::executeState_EventStartWait()
CourseSelectMgr::finalizeState_EventStartWait()
CourseSelectMgr::initializeState_SaveStartWindowOpen()
CourseSelectMgr::executeState_SaveStartWindowOpen()
CourseSelectMgr::finalizeState_SaveStartWindowOpen()
CourseSelectMgr::initializeState_SaveSelect()
CourseSelectMgr::executeState_SaveSelect()
CourseSelectMgr::finalizeState_SaveSelect()
CourseSelectMgr::initializeState_SaveWindowClose()
CourseSelectMgr::executeState_SaveWindowClose()
CourseSelectMgr::finalizeState_SaveWindowClose()
CourseSelectMgr::initializeState_SaveDecision()
CourseSelectMgr::executeState_SaveDecision()
CourseSelectMgr::finalizeState_SaveDecision()
CourseSelectMgr::initializeState_NowSave()
CourseSelectMgr::executeState_NowSave()
CourseSelectMgr::finalizeState_NowSave()
CourseSelectMgr::initializeState_SaveEndWindowOpen()
CourseSelectMgr::executeState_SaveEndWindowOpen()
CourseSelectMgr::finalizeState_SaveEndWindowOpen()
CourseSelectMgr::initializeState_SaveEndKeyWait()
CourseSelectMgr::executeState_SaveEndKeyWait()
CourseSelectMgr::finalizeState_SaveEndKeyWait()
CourseSelectMgr::initializeState_SaveEndDecision()
CourseSelectMgr::executeState_SaveEndDecision()
CourseSelectMgr::finalizeState_SaveEndDecision()
CourseSelectMgr::initializeState_TheEndSaveStartWindowOpen()
CourseSelectMgr::executeState_TheEndSaveStartWindowOpen()
CourseSelectMgr::finalizeState_TheEndSaveStartWindowOpen()
CourseSelectMgr::initializeState_TheEndSaveSelect()
CourseSelectMgr::executeState_TheEndSaveSelect()
CourseSelectMgr::finalizeState_TheEndSaveSelect()
CourseSelectMgr::initializeState_TheEndSaveDecision()
CourseSelectMgr::executeState_TheEndSaveDecision()
CourseSelectMgr::finalizeState_TheEndSaveDecision()
CourseSelectMgr::initializeState_TheEndSaveWindowClose()
CourseSelectMgr::executeState_TheEndSaveWindowClose()
CourseSelectMgr::finalizeState_TheEndSaveWindowClose()
CourseSelectMgr::initializeState_InitItemGetWindowOpenWait()
CourseSelectMgr::executeState_InitItemGetWindowOpenWait()
CourseSelectMgr::finalizeState_InitItemGetWindowOpenWait()
CourseSelectMgr::initializeState_InitItemGetWindowOpen()
CourseSelectMgr::executeState_InitItemGetWindowOpen()
CourseSelectMgr::finalizeState_InitItemGetWindowOpen()
CourseSelectMgr::initializeState_InitItemGetSelectButton()
CourseSelectMgr::executeState_InitItemGetSelectButton()
CourseSelectMgr::finalizeState_InitItemGetSelectButton()
CourseSelectMgr::initializeState_InitItemGetDecisionAnimeEndWait()
CourseSelectMgr::executeState_InitItemGetDecisionAnimeEndWait()
CourseSelectMgr::finalizeState_InitItemGetDecisionAnimeEndWait()
CourseSelectMgr::initializeState_KinopioHouseReturnWindowOpen()
CourseSelectMgr::executeState_KinopioHouseReturnWindowOpen()
CourseSelectMgr::finalizeState_KinopioHouseReturnWindowOpen()
sead::SafeArray2<sead::Vector3<float>, 9, 2>::fill(sead::Vector3<float> const&)
StateMgr<CourseSelectMgr, MStateFct, StateMethod>::~StateMgr()
CourseSelectMgr::initialize()
CourseSelectMgr::initSoundProc_()
CourseSelectMgr::waitEffectProc_()
CourseSelectMgr::initResProc_()
CourseSelectMgr::resWaitProc_()
CourseSelectMgr::initKinopioCheckProc_()
CourseSelectMgr::waitKinopioCheckProc_()
CourseSelectMgr::initLayoutProc_()
CourseSelectMgr::initActorCreateProc_()
CourseSelectMgr::waitActorCreateProc_()
CourseSelectMgr::resWaitSoundProc_()
CourseSelectMgr::setPainterCallbackProc_()
CourseSelectMgr::clearBgmInfo()
CourseSelectMgr::calc()
CourseSelectMgr::updateBgmInfo_()
CourseSelectMgr::draw2D(agl::lyr::RenderInfo const&)
CourseSelectMgr::draw2DPre3D(agl::lyr::RenderInfo const&)
CourseSelectMgr::draw3D()
CourseSelectMgr::drawFront2D(agl::lyr::RenderInfo const&)
CourseSelectMgr::drawOverlay2D(agl::lyr::RenderInfo const&)
CourseSelectMgr::draw2D_TV(agl::lyr::RenderInfo const&)
CourseSelectMgr::draw2DPre3DDRC(agl::lyr::RenderInfo const&)
CourseSelectMgr::draw2DDRC(agl::lyr::RenderInfo const&)
CourseSelectMgr::initializeCourseInfo()
CourseSelectMgr::LoadAllWorldRouteInfo()
CourseSelectMgr::SetCourseType_(WorldMgr::World, WorldMgr::CourseNumber, CourseSelectMgr::CourseType)
CourseSelectMgr::initializeWorldCourseInfo(WorldMgr::World)
CourseSelectMgr::SetWorldCourseNum(WorldMgr::World, WorldMgr::CourseNumber)
CourseSelectMgr::setRouteInfo(Model const*, WorldMgr::World, int)
CourseSelectMgr::resetRouteInfo()
CourseSelectMgr::getCsvDataP(int, int)
getConnectP
CourseSelectMgr::getConnectPoint(int, int, int)
CourseSelectMgr::isMenuBanningErea()
CourseSelectMgr::setCameraInfo()
CourseSelectMgr::getCourseNo(WorldMgr::World, int, int)
CourseSelectMgr::IsCourseType(WorldMgr::World, WorldMgr::CourseNumber, CourseSelectMgr::CourseType)
CourseSelectMgr::setShipPos(sead::Vector3<float>, WorldMgr::World, bool)
*/

class CourseSelectConnect;

// vtbl Address: 0x10047B48
class CourseSelectMgr
{
    // createInstance()                             Address: 0x021F8A40
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101CBE14
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x021FCB3C
    // SingletonDisposer_::sStaticDisposer          Address: 0x101CBE18
    // SingletonDisposer_::vtbl                     Address: 0x10047B38
    SEAD_SINGLETON_DISPOSER(CourseSelectMgr)

public:
    enum CourseType
    {
        
    };

public:
    // Address: 0x021F8590
    CourseSelectMgr();
    // Address: 0x021F8AC4
    virtual ~CourseSelectMgr();

    ChangePlayerNum& getChangePlayerNum()
    {
        return mChangePlayerNum;
    }

    // Address: 0x021F9FC8
    CourseSelectCsvData* getCsvDataP(s32 world_no, s32 sub_world_no);

    // Address: 0x021F9FEC
    CourseSelectConnect* getConnectP(s32 world_no, s32 sub_world_no);

protected:
    u32             _10[(0x2CC88 - 0x10) / sizeof(u32)];
    ChangePlayerNum mChangePlayerNum;
    u32             _3842c[(0x47820 - 0x3842C) / sizeof(u32)];
};
static_assert(sizeof(CourseSelectMgr) == 0x47824, "CourseSelectMgr size mismatch");
