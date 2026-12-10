#pragma once

#include <basis/seadTypes.h>

/*
TouchButtonGroup::update(bool, bool, sead::Vector2<float> const&)
TouchButtonGroup::updateIdle_(bool, bool, sead::Vector2<float> const&)
TouchButtonGroup::updateTouch_(bool, bool, sead::Vector2<float> const&)
TouchButtonGroup::updateDown_()
TouchButtonGroup::reset()
TouchButtonGroup::reset2()
TouchButtonGroup::reuse()
TouchButtonGroup::setNextButton(CursorAnimButton*)
TouchButtonGroup::startDown()
TouchButtonGroup::findButtonByName(sead::SafeStringBase<char> const&)
TouchButtonGroup::findButtonsByNameArray(CursorAnimButton**, sead::SafeStringBase<char> const*, int)
TouchButtonGroup::getCursorAnimButton_(int)
TouchButtonGroup::StartDisable(int)
TouchButtonGroup::KeepDisable(int)
TouchButtonGroup::IsDisableAnimeEnd(int)
TouchButtonGroup::IsDisableAnimePlaying(int)
TouchButtonGroup::StartEnable(int)
TouchButtonGroup::KeepEnable(int)
TouchButtonGroup::KeepEnable2(int)
TouchButtonGroup::IsEnableAnimeEnd(int)
TouchButtonGroup::IsEnableAnimePlaying(int)
TouchButtonGroup::IsOn()
TouchButtonGroup::isTouchMode()
TouchButtonGroup::isActive()
TouchButtonGroup::allActiveReset()
TouchButtonGroup::isDecideAnimeEnd()
TouchButtonGroup::allInitTouchOnOffAnime()
TouchButtonGroup::setSndNameDecideAllButton(char const*, CursorAnimButton::SpeakerType)
TouchButtonGroup::setSndNameOnAllButton(char const*, CursorAnimButton::SpeakerType)
TouchButtonGroup::setSndNameOffAllButton(char const*, CursorAnimButton::SpeakerType)
TouchButtonGroup::setSndNameSelectAllButton(char const*, CursorAnimButton::SpeakerType)
TouchButtonGroup::setSndNameCancelAllButton(char const*)
TouchButtonGroup::setSpeakerTypeCancel(CursorAnimButton::SpeakerType)
TouchButtonGroup::playCancel()
TouchButtonGroup::setNoSeSystem_(bool)
*/

class TouchButtonGroup
{
public:
    // Address: 0x02681FC4
    TouchButtonGroup();

protected:
    u32         mSeBackSpeakerType; // CursorAnimButton::SpeakerType?
    const char* mSeBack;
    u32         mExecStep;
    u32         _c[(0x34 - 0xC) / sizeof(u32)];
};
static_assert(sizeof(TouchButtonGroup) == 0x34, "TouchButtonGroup size mismatch");
