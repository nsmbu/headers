#pragma once

#include <fukidashi/FukidashiType.h>

#include <heap/seadDisposer.h>

/*
FukidashiMgr::create()
FukidashiMgr::execute()
FukidashiMgr::draw(agl::lyr::RenderInfo const&)

FukidashiMgr::exitLiftFukidashi(int)
FukidashiMgr::exitFukidashi(int, FukidashiType, int)
FukidashiMgr::onlyExitFukidashi(int, FukidashiType, int)
FukidashiMgr::onFukidashiFlag(int, FukidashiType)
FukidashiMgr::offFukidashiFlag(int, FukidashiType)
FukidashiMgr::ResetDisp(int)
FukidashiMgr::RestartDisp(int)

FukidashiMgr::getType(int) const
FukidashiMgr::changeFukidashiAnim(int, FukidashiType, nn::ui2d::Animator::PlayType)
FukidashiMgr::updateVisibleNPane()
FukidashiMgr::exitTouchOr3upMoonFukidashi()
*/

class FukidashiMgr
{
    // createInstance()                             Address: 0x024B2CF8
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D157C
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024B3B50
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D1580
    // SingletonDisposer_::vtbl                     Address: 0x100B6428
    SEAD_SINGLETON_DISPOSER(FukidashiMgr)

public:
    // Address: 0x024B2C70
    FukidashiMgr();

    // Address: 0x024B2D7C
    void createFukidashi(s32 player_no, FukidashiType type);

    // TODO: lowk gonna get ryguy to do these

    // Address: 0x024B2F04
    void hide(s32 player_no, FukidashiType type, s32 = 0);
    // Address: 0x024B2FC8
    void hideTemp(s32 player_no, FukidashiType type, s32 = 0);

    // Address: 0x024B3084
    void setComplete(s32 player_no, FukidashiType type);

    // Address: 0x024B32FC
    bool isVisible(s32 player_no) const;
};
//static_assert(sizeof(FukidashiMgr) == 0x8DEC, "FukidashiMgr size mismatch");
