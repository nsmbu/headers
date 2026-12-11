#pragma once

#include <layer/aglLayer.h>

// vtbl Address: 0x100BD6B8
class PerfLayer : public agl::lyr::Layer
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9E5C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA070
    SEAD_RTTI_OVERRIDE(PerfLayer, agl::lyr::Layer)

public:
    // Address: 0x024F9290
    PerfLayer();
    // Address: 0x024F92EC
    ~PerfLayer() override;

    // Address: 0x024F9340
    void preDrawImpl(const agl::lyr::RenderInfo& render_info) const override;
    // Address: 0x024F9344
    void postDrawImpl(const agl::lyr::RenderInfo& render_info) const override;

protected:
    u8  _41c;
};
static_assert(sizeof(PerfLayer) == 0x420, "PerfLayer size mismatch");
