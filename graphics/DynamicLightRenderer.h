#pragma once

#include <common/aglTextureData.h>
#include <common/aglShaderProgramArchive.h>
#include <gfx/seadProjection.h>
#include <heap/seadHeap.h>

enum DynamicLightLayerID
{
    
};

class DynamicLightRenderer
{
public:
    struct Vertex
    {
        
    };

public:
    // Address: 0x024DB424
    DynamicLightRenderer();
    // Address: 0x024DB51C
    ~DynamicLightRenderer();

    // Address: 0x0024DB718
    void prepare(sead::Heap* heap);

    // Address: 0x024DBCF4
    void drawLight(/* agl::DrawContext* draw_ctx, */ DynamicLightLayerID layer, const sead::OrthoProjection& projection, agl::TextureData* texture_data);

    // Address: 0x024DB5DC
    static void setupShaderLocation(agl::ShaderProgramArchive* archive, sead::Heap* heap);
};
//static_assert(sizeof(DynamicLightRenderer) == 0xC10, "DynamicLightRenderer size mismatch");
