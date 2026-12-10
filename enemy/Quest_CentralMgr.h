#pragma once

#include <heap/seadDisposer.h>

class Actor;

/*
Quest::CentralMgr::prepare()
Quest::CentralMgr::createRouteInfo_()
Quest::CentralMgr::destroy()
Quest::CentralMgr::destroyRouteInfo_()
Quest::CentralMgr::areaIn()
Quest::CentralMgr::createQuestActor_()
Quest::CentralMgr::areaInSecond()
Quest::CentralMgr::calcAreaInCamera_()
Quest::CentralMgr::areaOut()
Quest::CentralMgr::initRouteInfo_(int, int)
Quest::CentralMgr::searchQuestActorTag_(ActorInitDat*)
Quest::CentralMgr::createQuestActorFromTagInfo_(ActorInitDat const&)
Quest::CentralMgr::initPointInfo_(int, Quest::CentralMgr::RouteInfo const&)
Quest::CentralMgr::cnvRailIDtoIndex_(unsigned int) const
Quest::CentralMgr::cnvIndexToRailID_(unsigned int) const
Quest::CentralMgr::getPointInfoFromIndex(int, unsigned int)
Quest::CentralMgr::setQuestSucceedFinish(int, Quest::CourseID const&, QuestPrizeItem::ItemType, sead::Vector3<float>&)
Quest::CentralMgr::callStartEvent()
Quest::CentralMgr::isStartEventActive() const
Quest::CentralMgr::isCatchedEventActive() const
Quest::CentralMgr::callCatchedEvent(int)
Quest::CentralMgr::callCatchedEventEaten(int)
Quest::CentralMgr::callCatchedEventFadeOnly(int)
Quest::CentralMgr::calcAreaInCameraLuigiU_(sead::Vector2<float>*, float*, sead::Vector3<float> const&)
Quest::CentralMgr::calcAreaInCameraMarioU_(sead::Vector2<float>*, float*, sead::Vector3<float> const&)
Quest::CentralMgr::getQuestCourseID(Quest::CourseID*)
Quest::CentralMgr::isQuestDemo() const
Quest::CentralMgr::isStealTreasureDemo() const
Quest::CentralMgr::debugDraw()
*/

namespace Quest {

class CentralMgr
{
    // createInstance()                             Address: 0x02422BA0
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D0264
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x02423DB8
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D0268
    // SingletonDisposer_::vtbl                     Address: 0x1009DB94
    SEAD_SINGLETON_DISPOSER(CentralMgr)

public:
    // Address: 0x02422AE4
    CentralMgr();

    Actor* getTottenActor()
    {
        return mTottenActor;
    }

protected:
    u32     _10[(0x68 - 0x10) / sizeof(u32)];
    Actor*  mTottenActor;
    u32     _6c[(0x198 - 0x6C) / sizeof(u32)];
};
static_assert(sizeof(CentralMgr) == 0x198, "Quest::CentralMgr size mismatch");

}
