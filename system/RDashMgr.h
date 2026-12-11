#pragma once

#include <heap/seadDisposer.h>
#include <filedevice/cafe/seadCafeFSAFileDeviceCafe.h>

/*
RDashMgr::initialize(sead::Heap*)
RDashMgr::checkRDashInstalled_(sead::Heap*, sead::BufferedSafeStringBase<char>*)
*/

class RDashMgr
{
    // createInstance()                             Address: 0x029D49E8
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101E7D9C
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x029D4A68
    // SingletonDisposer_::sStaticDisposer          Address: 0x101E7DA0
    // SingletonDisposer_::vtbl                     Address: 0x1018A63C
    SEAD_SINGLETON_DISPOSER(RDashMgr)

public:
    // Address: 0x029D49A4
    RDashMgr();

    bool isRDash() const { return mIsRDash; }

protected:
    bool                        mIsDrivePresent;
    bool                        mIsRDash;
    sead::CafeFSAFileDevice*    mFileDevice;
};
static_assert(sizeof(RDashMgr) == 0x18, "RDashMgr size mismatch");
