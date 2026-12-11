#pragma once

#include <container/seadOffsetList.h>
#include <framework/seadTaskMgr.h>
#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <layer/aglDrawMethod.h>

class RenderObjScene;

/*
LayerMgr::setInstance_(sead::TaskBase*) //! TODO: srcsymrip needs update for this macro (also properly handle deleted constants)
LayerMgr::calc()
LayerMgr::draw()
LayerMgr::~LayerMgr()
LayerMgr::~LayerMgr()
LayerMgr::~LayerMgr()
LayerMgr::prepare()
LayerMgr::calcPerf_(agl::lyr::RenderInfo const&) const
LayerMgr::enter()
LayerMgr::NinPerformanceMode_ChangeProc()
LayerMgr::calcGPU(sead::ProcessMeterBarBase*)
LayerMgr::attachRenderObjScene(RenderObjScene*)
LayerMgr::drawDRC()
LayerMgr::getCorrespondingMethodTreeMgrTypeInfo() const
LayerMgr::attachCalcImpl()
LayerMgr::attachDrawImpl()
LayerMgr::detachCalcImpl()
LayerMgr::detachDrawImpl()
LayerMgr::pauseCalc(bool)
LayerMgr::pauseDraw(bool)
LayerMgr::pauseCalcRec(bool)
LayerMgr::pauseDrawRec(bool)
LayerMgr::getMethodTreeNode(int)
LayerMgr::debugDraw_(agl::lyr::RenderInfo const&) const
LayerMgr::LayerSystem2D::preDrawRenderStepImpl(agl::lyr::RenderInfo const&) const
LayerMgr::CalcGPUObj::updateGPUBufferGlobal()
LayerMgr::checkDerivedRuntimeTypeInfo(sead::RuntimeTypeInfo::Interface const*) const
LayerMgr::getRuntimeTypeInfo() const
LayerMgr::LayerSystem2D::~LayerSystem2D()
LayerMgr::LayerSystem2D::getRenderStepNum() const
LayerMgr::LayerSystem2D::getRenderStepName(int) const
LayerMgr::LayerGather::~LayerGather()
LayerMgr::LayerGather::getRenderStepNum() const
LayerMgr::LayerGather::getRenderStepName(int) const
LayerMgr::CaptureLayer::~CaptureLayer()
RenderObjLayer::checkDerivedRuntimeTypeInfo(sead::RuntimeTypeInfo::Interface const*) const
RenderObjLayer::getRuntimeTypeInfo() const
LayerMgr::CaptureLayer::getRenderStepNum() const
LayerMgr::CaptureLayer::getRenderStepName(int) const
RenderObjLayer::isRenderStepGPUCalc(int) const
RenderObjLayerBase::checkDerivedRuntimeTypeInfoStatic(sead::RuntimeTypeInfo::Interface const*)
LayerMgr::LayerLightMap::~LayerLightMap()
LayerMgr::LayerLightMap::getRenderStepNum() const
LayerMgr::LayerLightMap::getRenderStepName(int) const
LayerMgr::LayerLightMap::isRenderStepGPUCalc(int) const
LayerMgr::LayerFader::~LayerFader()
LayerMgr::LayerFader::getRenderStepNum() const
LayerMgr::LayerFader::getRenderStepName(int) const
LayerMgr::LayerDebug::~LayerDebug()
LayerMgr::LayerDebug::getRenderStepNum() const
LayerMgr::LayerDebug::getRenderStepName(int) const
*/

// vtbl Address: 0x100BB268
class LayerMgr : public sead::TaskBase
{
    // setInstance_()                               Address: 0x024E013C
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D2BE4
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024DFFE4
    SEAD_TASK_SINGLETON_DISPOSER(LayerMgr)

public:
    enum Layer
    {
        cLayer_Gather = 0,
        cLayer_Capture,
        cLayer_ReflectionLightMap,
        cLayer_Reflection_User,
        cLayer_LightMap,
        cLayer_User_0,
        cLayer_User_1,
        cLayer_User_2,
        cLayer_User_3,
        cLayer_User_4,
        cLayer_User_5,
        cLayer_User_6,
        cLayer_User_7,
        cLayer_User_8,
        cLayer_System,
        cLayer_15,                      // Unknown
        cLayer_16,                      // Unknown
        cLayer_Fader,
        cLayer_DRCMode,
        cLayer_DebugDraw,
        cLayer_ReflectionLightMap_DRC,
        cLayer_Reflection_User_DRC,
        cLayer_LightMap_DRC,
        cLayer_DRC_User_0,
        cLayer_DRC_User_1,
        cLayer_DRC_User_2,
        cLayer_DRC_User_3,
        cLayer_DRC_User_4,
        cLayer_System_DRC,
        cLayer_Fader_DRC,
        cLayer_DebugDraw_DRC,
        cLayer_Num
    };
    static_assert(cLayer_Num == 31);

public:
    // Address: 0x024E015C
    LayerMgr(const sead::TaskConstructArg& arg);

    // TODO
    // virtual ...

    // Address: 0x024E0E50
    void clearQueue();

    // Address: 0x024E0F84
    void calcDL();

    // TODO: can't find this symbol. might not exist in Ounce
    // Address: 0x024E0FEC
    void calcParallelExec();

    // Address: 0x024E1260
    void detachRenderObjScene(RenderObjScene* render_mgr);

    void setDRCUniqueView(bool enable)
    {
        mIsDRCUniqueView = enable;
    }

protected:
    agl::lyr::DrawMethod                    mDrawMethod;
    sead::MethodTreeNode                    _b8;
    sead::MethodTreeNode                    _10c;
    sead::MethodTreeNode                    _160;
    sead::Viewport                          mViewport;
    sead::OrthoProjection                   mProjection;
    sead::OrthoCamera                       mCamera;
    bool                                    mIsDRCUniqueView;                                   // false = TV framebuffer is duplicated to the DRC
    sead::OffsetList<RenderObjScene>    mRenderMgr;
    sead::CriticalSection                   mCriticalSection;
    u32                                     _320[4 / sizeof(u32)];
    u32                                     mRenderObjParallelExecuter[0x4024 / sizeof(u32)];   // TODO: RenderObjParallelExecuter
    u32                                     mGpuCalcObjTV[8 / sizeof(u32)];                     // TODO: GpuCalcObj
    u32                                     mGpuCalcObjDRC[8 / sizeof(u32)];                    // ^^^
};
static_assert(sizeof(LayerMgr) == 0x4358, "LayerMgr size mismatch");
