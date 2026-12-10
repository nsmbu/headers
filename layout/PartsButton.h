#pragma once

#include <game/SelectCursorType.h>
#include <input/SystemControllerWrapper.h>
#include <layout_sys/TouchButtonGroup.h>
#include <state/MStateMgr.h>

#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>

/*
PartsButton::initializeState_SelectWait()
PartsButton::executeState_SelectWait()
PartsButton::finalizeState_SelectWait()
PartsButton::initializeState_ActiveAnimeEndWait()
PartsButton::executeState_ActiveAnimeEndWait()
PartsButton::finalizeState_ActiveAnimeEndWait()
PartsButton::initializeState_ButtonSelect()
PartsButton::executeState_ButtonSelect()
PartsButton::finalizeState_ButtonSelect()
PartsButton::initializeState_DecisionAnimeEndWait()
PartsButton::executeState_DecisionAnimeEndWait()
PartsButton::finalizeState_DecisionAnimeEndWait()
PartsButton::initializeState_NowTouch()
PartsButton::executeState_NowTouch()
PartsButton::finalizeState_NowTouch()
PartsButton::initialize(PartsButton::Button const&, int)
PartsButton::execute()
PartsButton::setTouch_()
PartsButton::chkButtonGroup_()
PartsButton::getTouchPos_()
PartsButton::cansel()
PartsButton::cansel2()
PartsButton::getNowTouchButtonIdx_(CursorAnimButton*)
PartsButton::setDecideType_(PartsButton::DecideType)
PartsButton::onDecideSeOff()
PartsButton::setDragMode(unsigned int, nn::ui2d::AnimButton::DragMode, nn::util::Float2, nn::util::Float2)
PartsButton::setCursorButtonOff(PartsButton::Button const&, bool)
PartsButton::setSpeakerTypeDecide(CursorAnimButton::SpeakerType)
PartsButton::setSpeakerTypeOn(CursorAnimButton::SpeakerType)
PartsButton::setSpeakerTypeOff(CursorAnimButton::SpeakerType)
PartsButton::setSpeakerTypeSelect(CursorAnimButton::SpeakerType)
PartsButton::setSndNameDecide(PartsButton::Button const&, char const*)
PartsButton::setTouchDisable(PartsButton::Button const*, int, bool)
PartsButton::setTouchDisable(PartsButton::Button const&, bool)
PartsButton::setDisableNoTouch(PartsButton::Button)
PartsButton::setTouchEnable(PartsButton::Button const*, int)
PartsButton::setTouchEnable(PartsButton::Button const&, bool)
PartsButton::setEnableNoTouch(PartsButton::Button)
PartsButton::isButtonTouch()
PartsButton::isPushButtonOn(PartsButton::Button const&)
PartsButton::setPushButton(PartsButton::Button)
PartsButton::findButton(sead::SafeStringBase<char> const&)
*/

// vtbl Address: 0x100D6B34
class PartsButton
{
public:
    static const s32 cButtonMax = 41;

public:
    // Address: 0x025F8024
    PartsButton();
    // Address: 0x025F8230
    virtual ~PartsButton();

    bool isNoPadInput() const
    {
        return mIsNoPadInput;
    }

    // Address: 0x025F8788
    void setDecision();

    void resetDecideTrig()
    {
        mIsDecideTrig = false;
    }

protected:
    MStateMgr<PartsButton>              mStateMgr;
    TouchButtonGroup                 mButtonMgr;
    SystemControllerWrapper             mController;
    sead::SafeArray<u8, cButtonMax>     _1ec;
    sead::SafeArray<u8, cButtonMax>     _215;
    sead::SafeString                    mParentName;
    sead::Vector2f                      mPointerPos;
    s32                                 mCurButtonIdx;
    s32                                 mPrevButtonIdx;
    SelectCursorType                    mSelectCursorType;
    bool                                mIsDecideAnime;     // Maybe?
    bool                                _25d;
    bool                                mIsNoPadInput;
    bool                                mIsDecideTrig;
    bool                                _260;
    bool                                _261;
    bool                                mIsDpadTrig;
    bool                                _263[9];
    sead::SafeArray<u32, cButtonMax>    mButtonState;       // Maybe?
};
static_assert(sizeof(PartsButton) == 0x314, "PartsButton size mismatch");
