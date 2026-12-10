#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

class RenderObjBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9D00
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9F94
    SEAD_RTTI_BASE(RenderObjBase)

public:
    RenderObjBase()
    {
    }

    virtual void updateGPUBufferGlobal() = 0;
};
static_assert(sizeof(RenderObjBase) == 0x4, "RenderObjBase size mismatch");

class RenderObjScene;

class RenderObj : public RenderObjBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9D04
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9F98
    SEAD_RTTI_OVERRIDE(RenderObj, RenderObjBase)

public:
    RenderObj()
        : RenderObjBase()
    {
    }

    virtual void updateGPUBuffer(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_mgr) = 0;
    virtual void calcView(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_mgr) = 0;
    virtual void drawOpa(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_mgr) = 0;
    virtual void drawXlu(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_mgr) = 0;
    virtual void drawShadowOpa(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_mgr) { }
    virtual void drawReflectionOpa(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_mgr) { }
    virtual void drawReflectionXlu(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_mgr) { }
    virtual bool hasShadowCaster() const { return false; }

    sead::Vector3f& getOrderPos() { return mOrderPos; }
    const sead::Vector3f& getOrderPos() const { return mOrderPos; }

protected:
    sead::Vector3f mOrderPos;
};
static_assert(sizeof(RenderObj) == 0x10, "RenderObj size mismatch");
