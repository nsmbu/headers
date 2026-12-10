#pragma once

#include <utility/Angle3.h>

#include <common/aglShaderProgramArchive.h>
#include <heap/seadHeap.h>
#include <math/seadVector.h>

/*
BgRenderer::prepare(sead::Heap*)
BgRenderer::preDrawFinalKoopaShadow(agl::lyr::RenderInfo const&)
BgRenderer::allocGBuffer_(agl::lyr::RenderInfo const&)
BgRenderer::preDrawFinalKoopaOpa(agl::lyr::RenderInfo const&)
BgRenderer::allocAndBindGBuffer_(agl::lyr::RenderInfo const&)
BgRenderer::postDrawFinalKoopaOpa(agl::lyr::RenderInfo const&)
BgRenderer::preDrawLavaLine(agl::lyr::RenderInfo const&)
BgRenderer::postDrawLavaLine(agl::lyr::RenderInfo const&)
BgRenderer::preDrawLayer0Opa(agl::lyr::RenderInfo const&)
BgRenderer::postDrawLayer0Opa(agl::lyr::RenderInfo const&)
BgRenderer::preDrawLayer0PointLightOpa(agl::lyr::RenderInfo const&)
BgRenderer::postDrawLayer0PointLightOpa(agl::lyr::RenderInfo const&)
BgRenderer::drawLayer0(agl::lyr::RenderInfo const&)
BgRenderer::drawLayer_(agl::DrawContext*, sead::Viewport const&, sead::OrthoProjection const&, unsigned char)
BgRenderer::drawLayer0PointLight(agl::lyr::RenderInfo const&)
BgRenderer::drawLight_(agl::DrawContext*, DynamicLightLayerID, sead::OrthoProjection const&, agl::TextureData*)
BgRenderer::preDrawOpa(agl::lyr::RenderInfo const&)
BgRenderer::postDrawOpa(agl::lyr::RenderInfo const&)
BgRenderer::drawLayer2(agl::lyr::RenderInfo const&)
BgRenderer::drawLayer1(agl::lyr::RenderInfo const&)
BgRenderer::drawGrid_(agl::DrawContext*, sead::Viewport const&, sead::Camera const&, sead::OrthoProjection const&)
BgRenderer::reduceGBuffer(agl::lyr::RenderInfo const&)
BgRenderer::drawLayer12PointLight(agl::lyr::RenderInfo const&)
BgRenderer::fillAlphaForQuickSand(agl::lyr::RenderInfo const&)
BgRenderer::freeGBuffer(agl::lyr::RenderInfo const&)
BgRenderer::preDrawLightMask(agl::lyr::RenderInfo const&)
BgRenderer::postDrawLightMask(agl::lyr::RenderInfo const&)
BgRenderer::composeLayer0(agl::lyr::RenderInfo const&)
BgRenderer::preDrawDarkLightMask(agl::lyr::RenderInfo const&)
BgRenderer::postDrawDarkLightMask(agl::lyr::RenderInfo const&)
BgRenderer::composeDarkScreen(agl::lyr::RenderInfo const&)
BgRenderer::swapBuffer()

BgRenderer::pushUnitMtx_(unsigned char, sead::Matrix34<float> const&, unsigned int)
BgRenderer::flushObjUnit(unsigned char, agl::lyr::RenderInfo const&)
BgRenderer::flushUnit_(agl::DrawContext*, unsigned char, unsigned char, sead::Projection const&)
BgRenderer::pushUnit_(unsigned char, sead::Vector3<float> const&, unsigned int)

BgRendererUtil::replaceDummyTexture(Model*, sead::SafeStringBase<char> const&)
*/

class BgRenderer
{
    // createInstance()                             Address: 0x0268F428
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101DAFE8
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0269338C
    // SingletonDisposer_::sStaticDisposer          Address: 0x101DAFEC
    // SingletonDisposer_::vtbl                     Address: 0x100E5838
    SEAD_SINGLETON_DISPOSER(BgRenderer)

public:
    struct Vertex
    {
        
    };

public:
    // Address: 0x0268F5FC
    static void setupShaderLocation(agl::ShaderProgramArchive* archive, sead::Heap* heap);

public:
    // Address: 0x0268F034
    BgRenderer();
    // Address: 0x0268F4A8
    ~BgRenderer();

    // Address: 0x02693188
    void pushObjUnit(u8 layer, u32 unit, const sead::Vector3f& pos, const Angle3& rot, const sead::Vector3f& scale);

    // Address: Deleted
    void genMessage(sead::hostio::Context*);
};
//static_assert(sizeof(BgRenderer) == 0x12AFC, "BgRenderer size mismatch");
