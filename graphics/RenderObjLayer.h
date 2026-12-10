#pragma once

#include <graphics/PerfLayer.h>

class RenderObjScene;

// vtbl Address: 0x100BDCE8
class RenderObjLayerBase : public PerfLayer
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9E60
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA074
    SEAD_RTTI_OVERRIDE(RenderObjLayerBase, PerfLayer)

public:
    // Address: 0x024FC968
    RenderObjLayerBase();
    // Address: 0x024FC9D0
    ~RenderObjLayerBase() override;

    s32 getViewIndex() const { return mViewIndex; }

    // Address: 0x024FD008
    virtual void setPolygonOffset(/* agl::DrawContext*, */ s32 polygon_offset) const
    {
    }

    RenderObjScene* getRenderMgr() const
    {
        return mRenderMgr;
    }

    // Address: 0x024FCA24
    void bindRenderObjScene(RenderObjScene* render_scene);

protected:
    RenderObjScene* mRenderMgr;
    s32                 mViewIndex;
    void*               _428;
};
static_assert(sizeof(RenderObjLayerBase) == 0x42C, "RenderObjLayerBase size mismatch");

// vtbl Address: 0x100BDD50
class RenderObjLayer : public RenderObjLayerBase
{
public:
    enum RenderStep
    {
        cRenderStep_CalcView = 0,
        cRenderStep_UpdateGPUBuffer,
        cRenderStep_Opa,
        cRenderStep_Xlu,
        cRenderStep_Particle,
        cRenderStep_PostFx,
        cRenderStep_Num
    };
    static_assert(cRenderStep_Num == 6);

public:
    // Address: 0x024FCA6C
    RenderObjLayer();
    // Address: 0x024FCB18
    ~RenderObjLayer() override;

    // Address: 0x024FD00C
    u32 getRenderStepNum() const override { return cRenderStep_Num; }
    // Address: 0x024FCB6C
    sead::SafeString getRenderStepName(s32 idx) const override;

    // Address: 0x024FCBCC
    void initializeImpl(sead::Heap* heap) override;

    // Address: 0x024FD014
    bool isRenderStepGPUCalc(s32 idx) override { return idx == cRenderStep_UpdateGPUBuffer; }

    // Address: 0x024FCE18
    void setPolygonOffset(/* agl::DrawContext* */ s32 polygon_offset) const override;

    // Address: Deleted
    void genMessage(sead::hostio::Context*);

protected:
    // Address: 0x024FCCEC
    void draw_(const agl::lyr::RenderInfo& render_info) const;
    // Address: 0x024FCCD0
    void resetPolygonOffset_(/* agl::DrawContext* */) const;

protected:
    sead::Matrix44f mDepthShadowMtx;
    bool            _46c;
    f32             mPolygonOffsetFactor;
    f32             mPolygonOffsetUnits;
};
static_assert(sizeof(RenderObjLayer) == 0x478, "RenderObjLayer size mismatch");
