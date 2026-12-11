#pragma once

#include <map/Shape.h>

#include <common/aglShaderProgramArchive.h>
#include <common/aglTextureData.h>
#include <heap/seadHeap.h>

class LightMask
{
public:
    struct Vertex
    {
        sead::Vector3f pos;
        sead::Vector2f uv;
    };
    static_assert(sizeof(Vertex) == 0x14, "LightMask::Vertex size mismatch");

public:
    // Address: 0x0269A3F8
    LightMask();
    // Address: 0x0269A490
    ~LightMask();

    // Address: 0x0269AA60
    void pushLightMaskTriangle(Vertex*, agl::TextureData* texture, Shape::Type type);
    // Address: 0x0269A82C
    void pushLightMaskQuad(Vertex*, Vertex*, Vertex*, Vertex*, agl::TextureData* texture, Shape::Type type);

    // Address: 0x0269AB9C
    void draw(/* agl::DrawContext*, */ const sead::Matrix34f&, const sead::Matrix44f&);

    // Address: 0x0269A5E8
    void clear();
    // Address: 0x0269A614
    void prepareLightMask(sead::Heap* heap);

public:
    static void setupShaderLocation(agl::ShaderProgramArchive* archive, sead::Heap* heap);
};
//static_assert(sizeof(LightMask) == 0x5110, "LightMask size mismatch");
