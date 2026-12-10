#pragma once

#include <graphics/RenderObjScene.h>

#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <utility/aglDebugTexturePage.h>

/*
BgTexMgr::prepare(unsigned char, sead::Heap*)
BgTexMgr::areaIn()
BgTexMgr::areaOut()
BgTexMgr::calc()
BgTexMgr::draw(agl::lyr::RenderInfo const&)
BgTexMgr::drawAnimTexture_(agl::DrawContext*, unsigned int, int, int, int)
BgTexMgr::preDrawUpdateUnitOpa(agl::lyr::RenderInfo const&)
BgTexMgr::postDrawUpdateUnitOpa(agl::lyr::RenderInfo const&)
BgTexMgr::preDrawUpdateUnitXlu(agl::lyr::RenderInfo const&)
BgTexMgr::postDrawUpdateUnitXlu(agl::lyr::RenderInfo const&)
BgTexMgr::changeGrassUnitToNuki()

BgTexMgr::cUnitSize
BgTexMgr::cUnitSizeF
BgTexMgr::cOriginalUnitSizeF
BgTexMgr::cUnitWidthNum
BgTexMgr::cUnitHeightNum
*/

class BgTexMgr
{
    // createInstance()                             Address: 0x0269383C
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101DB014
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x02694EE4
    // SingletonDisposer_::sStaticDisposer          Address: 0x101DB018
    // SingletonDisposer_::vtbl                     Address: 0x100E5BFC
    SEAD_SINGLETON_DISPOSER(BgTexMgr)

protected:
    class BgUpdateCustomRenderer : public RenderObjScene::CallbackBase
    {
    public:
        void preDrawOpa(s32 view_index, s32 render_pass, const agl::lyr::RenderInfo& render_info) override;
        void preDrawXlu(s32 view_index, s32 render_pass, const agl::lyr::RenderInfo& render_info) override;
        void postDrawOpa(s32 view_index, s32 render_pass, const agl::lyr::RenderInfo& render_info) override;
        void postDrawXlu(s32 view_index, s32 render_pass, const agl::lyr::RenderInfo& render_info) override;
    };
    static_assert(sizeof(BgUpdateCustomRenderer) == 0x4, "BgTexMgr::BgUpdateCustomRenderer size mismatch");

    struct AnimeParam
    {
        bool    playing;
        bool    reverse;
        u32*    frame_delays;
        u32     frame_max;
        u32     frame;
        u32     delay_timer;
    };
    static_assert(sizeof(AnimeParam) == 0x14, "BgTexMgr::AnimeParam size mismatch");

    enum PaType
    {
        cPaType_Sub = 0,
        cPaType_Main
    };
    static_assert(sizeof(PaType) == 0x4, "BgTexMgr::PaType size mismatch");

public:
    // Address: 0x02693668
    BgTexMgr();
    // Address: 0x026938BC
    ~BgTexMgr();

    const agl::RenderBuffer& getTexRenderBuffer() const
    {
        return mTexRenderBuffer;
    }

protected:
    BgUpdateCustomRenderer                  mCustomRenderer;
    sead::SafeArray<agl::TextureData, 4>    mTex;
    sead::BitFlag32                         mFlag;
    u32                                     _288[4 / sizeof(u32)];
    sead::SafeArray<agl::TextureData, 4>    mNml;
    agl::RenderTargetColor                  mTexColorTarget;
    agl::RenderBuffer                       mTexRenderBuffer;
    agl::RenderTargetColor                  mNmlColorTarget;
    agl::RenderBuffer                       mNmlRenderBuffer;
    sead::OrthoProjection                   mProjection;
    sead::OrthoCamera                       mCamera;
    sead::SafeArray<agl::TextureData, 6>    mAnimeTex;
    sead::SafeArray<AnimeParam, 9>          mAnimeParam;
    PaType                                  mPaType;
    agl::utl::DebugTexturePage              mDebugTexturePage;
    bool                                    _f84;
};
static_assert(sizeof(BgTexMgr) == 0xF88, "BgTexMgr size mismatch");
