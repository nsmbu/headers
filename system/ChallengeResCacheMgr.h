#pragma once

#include <framework/seadCalculateTask.h>
#include <framework/seadTaskMgr.h>
#include <heap/seadFrameHeap.h>

/*
ChallengeResCacheMgr::prepareImpl_()

ChallengeResCacheMgr::checkDerivedRuntimeTypeInfo(sead::RuntimeTypeInfo::Interface const*) const
ChallengeResCacheMgr::getRuntimeTypeInfo() const
*/

// vtbl Address: 0x101857CC
class ChallengeResCacheMgr : public sead::CalculateTask
{
    // setInstance_()                               Address: 0x029C66D4
    // deleteInstance()                             Address: 0x029C6690
    // sInstance                                    Address: 0x101E7D54
    // SingletonDisposer_::~SingletonDisposer_()    Address: //!!
    SEAD_TASK_SINGLETON_DISPOSER(ChallengeResCacheMgr)

    //? SEAD_RTTI_OVERRIDE(ChallengeResCacheMgr, sead::CalculateTask)

public:
    // Address: 0x029C66F4
    ChallengeResCacheMgr(const sead::TaskConstructArg& arg);
    // Address: 0x029C6818
    ~ChallengeResCacheMgr() override { }

    // Address: 0x029C6778
    void prepare() override;
    // Address: 0x029C6898
    void enter() override { }
    // Address: 0x029C689C
    void calc() override { }

    // Address: 0x029c67dc
    void clearHeap();

    // Address: //!!
    sead::Heap* getHeap();
    // Address: 0x029C67F8
    void setEnableCaching();
    // Address: 0x029C6804
    void setDisableCaching();
    // Address: 0x029C6810
    bool isEnableCaching() const;

protected:
    sead::FrameHeap* mCacheHeap;
    bool             mIsEnableCacheHeap;
};
static_assert(sizeof(ChallengeResCacheMgr) == 0xD4, "ChallengeResCacheMgr size mismatch");
