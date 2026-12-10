#pragma once

#include <common/aglShaderProgramArchive.h>
#include <heap/seadHeap.h>

/*
TexQuadMgr::pushDrawQuad(TexQuadData::Vertex*, int, agl::TextureData*, TexQuadData::KindTexQuad)
TexQuadMgr::draw(agl::DrawContext*, RenderObjScene*)
TexQuadMgr::prepare()
TexQuadMgr::setDrawPriority(int, int, int)
TexQuadMgr::setDrawContext(sead::GraphicsContext*, int)
TexQuadMgr::setTextureType(agl::TextureWrapType, agl::TextureWrapType, agl::TextureWrapType, agl::TextureFilterType, agl::TextureMipFilterType, int)
TexQuadMgr::pushTexture(agl::TextureData*, int)
*/

class TexQuadMgr
{
    // createInstance()                             Address: 0x0250A698
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D2DB0
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0250AB80
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D2DB4
    // SingletonDisposer_::vtbl                     Address: 0x100BE974
    SEAD_SINGLETON_DISPOSER(TexQuadMgr)

public:
    // Address: 0x0250A5DC
    TexQuadMgr();
    // Address: 0x0250a718
    ~TexQuadMgr();

    // Address: 0x0250A72C
    static void setupShaderLocation(agl::ShaderProgramArchive* archive, sead::Heap* heap);
};
//static_assert(sizeof(TexQuadMgr) == 0x44, "TexQuadMgr size mismatch");
