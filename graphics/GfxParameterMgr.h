#pragma once

#include <heap/seadDisposer.h>
#include <resource/seadSharcArchiveRes.h>
#include <utility/aglParameterIO.h>

/*
GfxParameterMgr::saveCallback_(agl::utl::IParameterIO::CallbackArg const&)
GfxParameterMgr::prepare(sead::Heap*)
GfxParameterMgr::loadDof(sead::SafeStringBase<char> const&, sead::Heap*)
*/

// vtbl Address: 0x100BAD04
class GfxParameterMgr
{
    // createInstance()                             Address: 0x024DF350
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D2B90
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024DF7C8
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D2B94
    // SingletonDisposer_::vtbl                     Address: 0x100BACF4
    SEAD_SINGLETON_DISPOSER(GfxParameterMgr)

public:
    // Address: 0x024DF254
    GfxParameterMgr();
    // Address: 0x024DF3D0
    virtual ~GfxParameterMgr();

    // Address: 0x024DF5A8
    void setCallback(agl::utl::IParameterIO* param);

    // Address: 0x024DF5CC
    void* loadEnv(const sead::SafeString& name, sead::Heap* heap = nullptr);
    // Address: 0x024DF6C4
    void* loadLMap(const sead::SafeString& name, sead::Heap* heap = nullptr);

protected:
    // Address: 0x024DF5B4
    void* loadImpl_(const sead::SafeString& filename, sead::Heap* heap);

protected:
    sead::SharcArchiveRes*  mPackArc;
    u32                     mDelegateData[8]; // Same idea as agl::lyr::DrawMethod
    u32                     _34;
};
static_assert(sizeof(GfxParameterMgr) == 0x3C, "GfxParameterMgr size mismatch");
