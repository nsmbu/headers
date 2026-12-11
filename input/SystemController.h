#pragma once

#include <controller/seadController.h>

/*
SystemController::updateDeviceStyle_()
SystemController::changeStyle(SystemController::Style)
SystemController::updateDeviceConnection_()
SystemController::getBatteryLevel() const
SystemController::requestUpdateInfo()
SystemController::isUpdateInfoComplete() const
SystemController::updatePadHoldFamicomStyle_(sead::NinJoyNpadController*)
SystemController::updateShakeTrigger_()
SystemController::isAnalogStickOrCrossBtn_(sead::Controller const*, sead::NinJoyNpadDevice::Style) const
SystemController::getShakeThreshold()
SystemController::getActiveShakeThreshold()
SystemController::invalidateKeyInfo_()
SystemController::setIdle_()
SystemController::saveKeyInfoForHBM()
SystemController::registSaveKeyInfo_()
SystemController::controllerStyle_setVibrationDeviceHandle()
SystemController::isConnected() const
*/

// vtbl Address: 0x100BF504
class SystemController : public sead::Controller
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9D40
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EAE78
    SEAD_RTTI_OVERRIDE(SystemController, sead::Controller)

public:
    enum ID
    {
        // Single player mode
        cID_CafeDRC_SinglePlayer    = 0,

        // Multiplayer mode
        cID_CafeRemote_1            = cID_CafeDRC_SinglePlayer,
        cID_CafeRemote_2,
        cID_CafeRemote_3,
        cID_CafeRemote_4,
        cID_CafeDRC_Multiplayer,

        cID_Max
    };

public:
    /**
     * @par id See @c SystemController::ID
     * @par Address: 0x02511C40
     */
    SystemController(sead::ControllerMgr* mgr, s32 id);
    // Address: Deleted
    ~SystemController() override;

protected:
    // Address: 0x02512F2C
    void calcImpl_() override;

    // Address: 0x025124D8
    void calcRemote_Core_(const sead::Controller* controller);
    // Address: 0x025127F8
    void calcRemote_Nunchuk_(const sead::Controller* controller);
    // Address: 0x02512088
    void calcRemote_URCC_(const sead::Controller* controller);
    // Address: 0x025121F4
    void calcRemote_URCC_Acc_(const sead::Controller* controller);

protected:
    u32 _15c[(0x1D4 - 0x15C) / sizeof(u32)];
};
static_assert(sizeof(SystemController) == 0x1D4, "SystemController size mismatch");
