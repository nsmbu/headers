#pragma once

#include <graphics/Mii_CafeResInitializer.h>
#include <graphics/Mii_ModelGpuInitializer.h>
#include <graphics/Mii_ShaderProgram.h>
#include <graphics/Mii_IconFacelineShaderProgram.h>
#include <graphics/Mii_SlotMgr.h>

/*
Mii::CentralMgr::SingletonDisposer_::~SingletonDisposer_()
Mii::CentralMgr::SingletonDisposer_::~SingletonDisposer_()
Mii::CentralMgr::SingletonDisposer_::~SingletonDisposer_()
Mii::CentralMgr::createInstance(sead::Heap*)
Mii::CentralMgr::deleteInstance()
Mii::CentralMgr::CentralMgr()
Mii::CentralMgr::CentralMgr()
Mii::CentralMgr::calcAsync_(sead::Thread*, long)
Mii::CentralMgr::~CentralMgr()
Mii::CentralMgr::~CentralMgr()
Mii::CentralMgr::~CentralMgr()
Mii::CentralMgr::getMiiUnitMgrHeapSize(EMiiType, unsigned int)
Mii::CentralMgr::calcTypeBufferSize_(EMiiType) const
Mii::CentralMgr::createMiiUnitMgr(EMiiType, unsigned int, sead::Heap*)
Mii::CentralMgr::createMiiUnitHeap_(EMiiType, int, sead::Heap*)
Mii::CentralMgr::destroyMiiUnitMgr(EMiiType)
Mii::CentralMgr::destroyMiiUnitHeap_(EMiiType, int)
Mii::CentralMgr::canDestroyMiiUnitMgr()
Mii::CentralMgr::setupMiiCreateArg(MiiCreateArg*, EMiiType) const
Mii::CentralMgr::createMiiSync(MiiCreateArg const&, EMiiType, int)
Mii::CentralMgr::createMiiSyncInThread(MiiCreateArg const&, EMiiType, int)
Mii::CentralMgr::acquireWork_(bool)
Mii::CentralMgr::releaseWork_(int)
Mii::CentralMgr::destroyMiiSync(MiiUnit*)
Mii::CentralMgr::searchMiiUnit_(MiiUnit const*, EMiiType*, int*) const
Mii::CentralMgr::destroyMiiSync(EMiiType, int)
Mii::CentralMgr::clearMiiUnitHeap_(EMiiType, int)
Mii::CentralMgr::destroyAllMiiSync(EMiiType)
Mii::CentralMgr::reqDestroyMiiAsync(MiiUnit*)
Mii::CentralMgr::reqDestroyMiiAsync(EMiiType, int)
Mii::CentralMgr::reqDestroyAllMiiAsync(EMiiType)
Mii::CentralMgr::draw(agl::DrawContext*) const
Mii::CentralMgr::initializeGSysMiiResource_(sead::Heap*)
Mii::CentralMgr::calcWorkBufferSize_(EMiiType) const
Mii::CentralMgr::calc()
Mii::CentralMgr::calcInner_()
Mii::CentralMgr::tryCreateMiiAsync_(MiiCreateArg const&, EMiiType, int)
Mii::CentralMgr::requestDelegate_(sead::IDelegate*)
Mii::CentralMgr::popDelegate_()

*/

namespace Mii {

class CentralMgr
{
    // createInstance()                             Address: 0x024E80D4
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D2CC4
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024E81EC
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D2CC8
    // SingletonDisposer_::vtbl                     Address: 0x100BBE34
    SEAD_SINGLETON_DISPOSER(CentralMgr)

public:
    // Address: 0x024E8068
    CentralMgr();

    ~CentralMgr()
    {
        destroy();
    }

    // Address: 0x024E815C
    bool prepare();
    // Address: 0x024E8154
    void destroy();

    ModelGpuInitializer& getModelGpuInitializer()
    {
        return mModelGpuInitializer;
    }

    ShaderProgram& getShader()
    {
        return mShader;
    }

    IconFacelineShaderProgram& getIconFacelineShader()
    {
        return mIconFacelineShader;
    }

protected:
    CafeResInitializer          mResInitializer;
    ModelGpuInitializer         mModelGpuInitializer;
    ShaderProgram               mShader;
    IconFacelineShaderProgram   mIconFacelineShader;
    SlotMgr                     mSlotMgr;
};
static_assert(sizeof(CentralMgr) == 0x1300, "Mii::CentralMgr size mismatch");

} // namespace Mii
