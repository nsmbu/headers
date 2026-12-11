#pragma once

#include <common/aglTextureData.h>
#include <controller/seadControllerMgr.h>
#include <filedevice/seadAliasFileDevice.h>
#include <filedevice/seadAnyFileDevice.h>
#include <framework/seadCalculateTask.h>

/*
InitializeAppBootTime()
CheckTimeAppBootLogoOver()
RootTask::prepareImpl_()
RootTask::loadLayoutPack_(sead::Heap*, bool, bool)
RootTask::shrinkHeap_(sead::Heap*, unsigned int)
RootTask::loadAllLayoutArchivesInDirectory_(sead::Heap*, sead::SafeStringBase<char> const&)
RootTask::loadLayoutArchiveImpl_(sead::Heap*, sead::SafeStringBase<char> const&, sead::SafeStringBase<char> const&)
*/

// vtbl Address: 0x1018A8F0
class RootTask : public sead::CalculateTask
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9C8C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EBB2C
    SEAD_RTTI_OVERRIDE(RootTask, RootTask)

public:
    // Address: 0x029D4B64
    RootTask(const sead::TaskConstructArg& arg);
    // Address: 0x029D5BC4
    ~RootTask() override { }

    // Address: 0x029D4CA0
    void prepare() override;
    // Address: 0x029D5B6C
    void enter() override;
    // Address: 0x029D5B78
    void calc() override;

protected:
    sead::AliasFileDevice*          mCommonFileDevice;
    sead::AliasFileDevice*          mLocalFileDevice;
    sead::AliasFileDevice*          mPlatformFileDevice;
    sead::AnyFileDevice*            mAnyFileDevice;
    sead::ControllerMgr::Parameter  mControllerParameter;
    agl::TextureData                mLastFrame;
    agl::TextureData                mLastFrameDRC;
    bool                            mIsLastFrameValid;
    bool                            mIsLastFrameDRCValid;
};
static_assert(sizeof(RootTask) == 0x220, "RootTask size mismatch");
