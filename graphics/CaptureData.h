#pragma once

#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>

/*
CaptureData::CaptureData(CaptureData::Config const&)
CaptureData::CaptureData(CaptureData::Config const&)
CaptureData::clearBuffer(agl::DrawContext*, sead::Color4f const&, float, unsigned int)
*/

class CaptureData
{
public:
    struct Config
    {
        u32                 width;
        u32                 height;
        agl::TextureFormat  format;
    };
    static_assert(sizeof(Config) == 0xC, "CaptureData::Config size mismatch");

public:
    CaptureData()
    {
    }

    const agl::TextureData& getColorTexture() const
    {
        return mColorTexture;
    }

    const agl::TextureData& getDepthTexture() const
    {
        return mDepthTexture;
    }

    agl::RenderBuffer& getRenderBuffer()
    {
        return mRenderBuffer;
    }

    const agl::RenderBuffer& getRenderBuffer() const
    {
        return mRenderBuffer;
    }

    Config& getConfig()
    {
        return mConfig;
    }

    const Config& getConfig() const
    {
        return mConfig;
    }

protected:
    // Address: 0x024D5D3C
    void prepareColor_(sead::Heap* heap);
    // Address: 0x024D5DC8
    void prepareDepth_(sead::Heap* heap);

protected:
    agl::RenderTargetColor  mColorTarget;
    agl::TextureData        mColorTexture;
    u8*                     mColorImage;
    agl::RenderTargetDepth  mDepthTarget;
    agl::TextureData        mDepthTexture;
    u8*                     mDepthImage;
    agl::RenderBuffer       mRenderBuffer;
    Config                  mConfig;
};
static_assert(sizeof(CaptureData) == 0x450, "CaptureData size mismatch");
