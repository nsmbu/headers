#pragma once

#include <heap/seadDisposer.h>

/*
SystemControllerMgr::resetPlayReportControllerInfo()
SystemControllerMgr::isRemoteDecideButtonTrig() const
SystemControllerMgr::isRemoteConnected() const
SystemControllerMgr::requestUpdateInfo(int)
SystemControllerMgr::updateInfoCallback_(int, int)
SystemControllerMgr::updateInfoCallbackImpl_(int, int)
SystemControllerMgr::getBatteryLevel(int) const
SystemControllerMgr::getRemote0BatteryLevel() const
SystemControllerMgr::disconnect(int) const
SystemControllerMgr::disconnectCh1ToCh3() const
SystemControllerMgr::disconnectAll() const
SystemControllerMgr::setDRCFilterType(SystemControllerMgr::DRCFilterType)
SystemControllerMgr::genMessage(sead::hostio::Context*)
SystemControllerMgr::listenPropertyEvent(sead::hostio::PropertyEvent const*)
SystemControllerMgr::isCtrlSupported(int) const
SystemControllerMgr::isCtrlUnknown(int) const
SystemControllerMgr::controllerStyle_setVibrationDeviceHandle()
SystemControllerMgr::isHorizontalType(int)
SystemControllerMgr::controllerDisconnectCheckProc()
SystemControllerMgr::pauseOffWarningForConSupProc_()
SystemControllerMgr::isConSupCheckPlace_()
SystemControllerMgr::isConSupStopBgmPlace_()
SystemControllerMgr::setControllerSupport_Num(int)
SystemControllerMgr::pauseOffWarningForConSup()
SystemControllerMgr::isTitleMenuHandHeldButton()
SystemControllerMgr::isTitleMenuProconButton(int)
SystemControllerMgr::controllerCountCheck(int)
SystemControllerMgr::checkSeadMaskCheckTrig(int, unsigned int, bool)
SystemControllerMgr::checkSeadMaskCheckHold(int, unsigned int, bool)
SystemControllerMgr::checkSeadMaskCheckHoldForSkySpin(int, unsigned int)
SystemControllerMgr::getControllerDeviceStyle(int)
SystemControllerMgr::swapControllerSet1P()
SystemControllerMgr::isHoldAllAndTrigAny(int, unsigned int)
SystemControllerMgr::set_useConnectDeviceCount(int)
*/

class SystemControllerMgr
{
    // createInstance()                             Address: 0x02513898
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D2E40
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x02513E88
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D2E44
    // SingletonDisposer_::vtbl                     Address: 0x100BF660
    SEAD_SINGLETON_DISPOSER(SystemControllerMgr)

public:
    enum SetUpType
    {
        cSetUp_AB_XY = 0,
        cSetUp_AX_BY
    };
    static_assert(sizeof(SetUpType) == 4);

public:
    // Address: 0x02513780
    SystemControllerMgr();

    bool isURCC(s32 controller_index) const;

    void enterHBM();
    void exitHBM();

    void setRemoteEnable(bool enable)
    {
        mIsRemoteEnable = enable;
    }

protected:
    s32         mDRCTouchPanelIndex;
    SetUpType   mSetUpType;
    bool        mIsRemoteEnable;
    u32         _1c[(0xB0 - 0x1C) / sizeof(u32)];

};
static_assert(sizeof(SystemControllerMgr) == 0xB0, "SystemControllerMgr size mismatch");
