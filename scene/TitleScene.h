#pragma once

#include <framework/seadCalculateTask.h>
#include <framework/seadTaskMgr.h>

/*
TitleScene::prepareImpl_()
*/

// vtbl Address: 0x10179C74
class TitleScene : public sead::CalculateTask
{
public:
    // Address: 0x0299AC54
    TitleScene(const sead::TaskConstructArg& arg);
    // Address: 0x0299ABEC
    ~TitleScene() override;

    // Address: 0x0299ACCC
    void prepare() override;
    // Address: 0x0299AE28
    void enter() override;
    // Address: 0x0299AE48
    void exit() override;
    // Address: 0x0299AE3C
    void calc() override;
};
static_assert(sizeof(TitleScene) == sizeof(sead::CalculateTask), "TitleScene size mismatch");

// Address: 0x0202B51C
extern template
sead::TaskBase* sead::TTaskFactory<TitleScene>(const sead::TaskConstructArg& arg);
