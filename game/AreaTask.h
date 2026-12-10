#pragma once

#include <input/SystemControllerWrapper.h>
#include <player/PlayerEnum.h>

#include <framework/seadCalculateTask.h>
#include <framework/seadTaskMgr.h>
#include <layer/aglRenderInfo.h>
#include <math/seadBoundBox.h>

/*
AreaTask::setInstance_(sead::TaskBase*) //! TODO: requires srcsymrip update
AreaTask::prepareDestory()
AreaTask::prepare()
AreaTask::prepareImpl_()
AreaTask::getAreaStartRouteNo_() const
AreaTask::createLayout()
AreaTask::enter()
AreaTask::onFirstCalc_()
AreaTask::prepareAA(agl::lyr::RenderInfo const&)
AreaTask::gather(agl::lyr::RenderInfo const&) const
AreaTask::drawLayerUpdateBG(agl::lyr::RenderInfo const&) const
AreaTask::drawFinalKoopaShadow(agl::lyr::RenderInfo const&) const
AreaTask::drawLayer3D(agl::lyr::RenderInfo const&) const
AreaTask::drawApplyAA(agl::lyr::RenderInfo const&)
AreaTask::drawLayer2D(agl::lyr::RenderInfo const&) const
AreaTask::drawLayerSystem(agl::lyr::RenderInfo const&) const
AreaTask::drawLayerMenu3D(agl::lyr::RenderInfo const&) const
AreaTask::initFrame()
AreaTask::calc()
AreaTask::calcActive_()
AreaTask::calcPause_()
AreaTask::calcError_()
AreaTask::calcExit_()
AreaTask::changeActiveState_()
AreaTask::appearOtehonBlockWindow_()
AreaTask::changePauseState_(int)
MiniGameMgr* sead::DynamicCast<MiniGameMgr*, ActorBase>(ActorBase*)
AreaTask::appearOtehonBlockWindow(int)
AreaTask::appearOtehonClearWindow()
AreaTask::appearChallengeDialog()
AreaTask::appearPlayRecordDialog(int)
AreaTask::appearPlayStaffCreditDialog(int)
AreaTask::changePauseStateStepExecute_()
AreaTask::reserveExit()
AreaTask::reserveRetry()
AreaTask::reserveOtehon()
AreaTask::changeErrorState_()
AreaTask::hasNextArea() const
AreaTask::getNextGoToByRouteNo_(unsigned char, unsigned char*) const
AreaTask::hasPrevArea() const
AreaTask::reserveCoinEditNextAreaChange()
AreaTask::reserveCoinEditPrevAreaChange()
AreaTask::reserveCoinEditAreaChangeIdx(unsigned int)
AreaTask::drawReplayDebugInfo_(agl::lyr::RenderInfo const&) const
AreaTask::convertTouchPosToWorldPos(sead::Vector2<float>*, sead::Vector2<int> const&) const
AreaTask::exit()
AreaTask::onDestroy()
AreaTask::genMessage(sead::hostio::Context*)
AreaTask::createFrameInstance()
AreaTask::drawLayout(agl::lyr::RenderInfo const&) const
AreaTask::updateAttentionWindowEdit()
AreaTask::outAttentionWindowEdit()
AreaTask::inAttentionWindowEdit()
*/

// vtbl Address: 0x100B6984
class AreaTask : public sead::CalculateTask
{
    // setInstance_()                               Address: 0x024B5378
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D1598
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024B5228
    SEAD_TASK_SINGLETON_DISPOSER(AreaTask)

public:
    enum LoopType
    {
        
    };

public:
    // Address: 0x024B5398
    AreaTask(const sead::TaskConstructArg& arg);
    // Address: 0x024B5254
    ~AreaTask() override;

    sead::BoundBox2f& getBound() { return mBound; }
    const sead::BoundBox2f& getBound() const { return mBound; }

    LoopType getLoopType() const { return mLoopType; }
    // Address: 0x024B5B20
    void initialLoopType_();

    // Address: 0x024B814C
    void reserveAreaChange();

    // Address: 0x024B7808
    void reserveDeath();
    // Address: 0x024B77DC
    void reserveGoal();
    // Address: 0x024B8158
    void reserveSecretGoal();
    // Address: 0x024B8184
    void reserveEnemyDown();
    // Address: 0x024B81AC
    void reserveEnemyDisregard();
    // Address: 0x024B81D4
    void reserveSubjectClear();

    // Address: 0x024B84A8
    void drawLayer3D(const agl::lyr::RenderInfo& render_info) const;
    // Address: 0x024B8B98
    void drawDebug(const agl::lyr::RenderInfo& render_info) const;

    // Address: 0x024B8034
    f32 convertLoopPosX(f32 x) const;

protected:
    u8                      _c9;
    bool                    mIsPrepareDone;
    bool                    mIsDrawMethodReady;
    SystemControllerWrapper    mControllerWrapper[cPlayerNum];
    sead::BoundBox2f        mBound;
    LoopType                mLoopType;
    u32                     _730[(0xBE4 - 0x730) / sizeof(u32)];
};
static_assert(sizeof(AreaTask) == 0xBE4, "AreaTask size mismatch");
