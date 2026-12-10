#pragma once

#include <input/PadCommon.h>
#include <input/SystemController.h>

#include <controller/seadControllerWrapper.h>

/*
SystemControllerWrapper::initialize(int)
SystemControllerWrapper::getLastInputSrc() const
SystemControllerWrapper::isPauseMenuButton()
*/

class SystemControllerWrapper : public sead::ControllerWrapper
{
public:
    static const u8 cPadConfig[cPadIdxCommon_Num];

public:
    // Addreess: 0x02511C40
    SystemControllerWrapper();
    // Address: Deleted
    ~SystemControllerWrapper() override;

    void calc(u32 prev_hold, bool prev_pointer_on) override;
    
    void initialize(s32 id);
};
static_assert(sizeof(SystemControllerWrapper) == sizeof(sead::ControllerWrapper), "SystemControllerWrapper size mismatch");
