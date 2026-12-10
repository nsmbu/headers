#pragma once

#include <common/aglShaderProgramArchive.h>
#include <common/aglIndexStream.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <common/aglVertexBuffer.h>
#include <common/aglVertexAttribute.h>
#include <heap/seadHeap.h>

/*
MosaicFilter::prepare(sead::Heap*)
MosaicFilter::allocAndCapture(agl::lyr::RenderInfo const&)
MosaicFilter::draw(agl::lyr::RenderInfo const&, agl::TextureData const*, float) const
MosaicFilter::freeTexture(agl::TextureData*) const
*/

class MosaicFilter
{
public:
    struct Vertex
    {
        sead::Vector3f pos;
        sead::Vector2f uv;
    };

public:
    // Address: 0x024F8598
    MosaicFilter();
    // Address: Deleted
    virtual ~MosaicFilter();

    // Address: 0x024F864C
    static void setupShaderLocation(agl::ShaderProgramArchive* archive, sead::Heap* heap);

    // Address: Deleted
    void genMessage(sead::hostio::Context*);

protected:
    agl::ShaderProgramArchive* mShaderArchive;
    agl::ShaderProgram* mShaderProgram;
    Vertex mVertexData[4];
    u16 mIndexData[6];
    agl::VertexBuffer mVertexBuffer;
    agl::IndexStream mIndexStream;
    agl::VertexAttribute mVertexAttribute;
    agl::RenderTargetColor mRenderTargetColor;
    agl::RenderBuffer mRenderBuffer;
};
static_assert(sizeof(MosaicFilter) == 0x4EC, "MosaicFilter size mismatch");
