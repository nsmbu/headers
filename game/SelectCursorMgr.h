#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <layer/aglRenderInfo.h>

/*
SelectCursorMgr::drawOverlay(agl::lyr::RenderInfo const&)
SelectCursorMgr::SelectCursorSetup(CursorAnimButton*, int, bool)
SelectCursorMgr::cancel(int)
SelectCursorMgr::setFadeout(int)
SelectCursorMgr::setFourCornersPos()
*/

class SelectCursorMgr
{
    // createInstance()                             Address: 0x024C635C
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D17A8
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024C6930
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D17AC
    // SingletonDisposer_::vtbl                     Address: 0x100B8600
    SEAD_SINGLETON_DISPOSER(SelectCursorMgr)

public:
    // Address: 0x024C6298
    SelectCursorMgr();

    // Address: 0x024C63E0
    void create();

    // Address: 0x024C6500
    void execute();

    // Address: 0x024C65A0
    void draw(const agl::lyr::RenderInfo& render_info);

    // Address: 0x024C6680
    void drawDRC(const agl::lyr::RenderInfo& render_info);

protected:
    sead::SafeArray<
        u32[0xECC / sizeof(u32)],   // SelectCursor
        24
    > mLayout;
    sead::SafeArray<
        u32[0xEC8 / sizeof(u32)],   // SelectCursorMini
        24
    > mMiniLayout;
    u32                             _2c5f0;
    u8                              _2c5f4;
};
static_assert(sizeof(SelectCursorMgr) == 0x2C5F8, "SelectCursorMgr size mismatch");
