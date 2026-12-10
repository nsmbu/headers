#pragma once

#include <framework/cafe/seadGameFrameworkCafe.h>

#include <cafe/procui.h>

// vtbl Address: 0x10185280
class AppFramework : public sead::GameFrameworkCafe
{
    //? SEAD_RTTI_OVERRIDE(AppFramework, sead::GameFrameworkCafe)

public:
    // Address: 0x029C4DB4
    AppFramework(const CreateArg& arg);
    // Address: Deleted
    ~AppFramework() override;

    // Address: 0x029C4F74
    void run(sead::Heap* heap, const sead::TaskBase::CreateArg& root_create_arg, const RunArg& run_arg) override;
    // Address: 0x029C4FE0
    void createProcessMeter(sead::TaskBase* root_task) override;

protected:
    // Address: 0x029C4FE4
    void procDraw_() override;
    // Address: 0x029C5104
    void calc_();
    // Address: 0x029C52CC
    void procCalc_() override;
    // Address: 0x029C53F8
    void swapBuffer_() override;
    // Address: 0x029C5604
    void waitStartDisplayLoop_() override;

protected:
    sead::MultiProcessMeterBar<1>   mLayerMgrCalcMeter; // sead::MultiProcessMeterBar<???>
    sead::MultiProcessMeterBar<1>   _380;               // sead::MultiProcessMeterBar<???>
    bool                            mFirstSwapDone;
    s32                             _38C;
    s32                             _390;
    ProcUIStatus                    mProcUIStatus;
};
static_assert(sizeof(AppFramework) == 0x398, "AppFramework size mismatch");
