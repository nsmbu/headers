#pragma once

#include <player/PlayerEnum.h>

#include <container/seadPtrArray.h>
#include <container/seadTList.h>
#include <effect/EffectLabel.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>

/*
inlined
PtclMgr::execZsortEmitterArray_()

inlined? or reworked
PtclMgr::drawEmitter_(agl::DrawContext*, PtclDrawGroupID, sead::FixedPtrArray<nn::vfx::Emitter, 256>*)

PtclDrawGroupID getCalcGroupID_(s32, PtclResID) const
*/

namespace sead { namespace ptcl {

class PtclSystem;

} } // namespace sead::ptcl

namespace nw { namespace eft {

struct  EmitterInstance;
class   EmitterSet;
class   Handle;

} } // namespace nw::eft

namespace agl {

class TextureSampler;

namespace lyr {

class RenderInfo;

} } // namespace agl::lyr

class   LevelEffect;
class   LevelEffectBase;
class   PtclColorMgr;
class   PtclParallelExecuter;
struct  PtclParam;
class   PtclParamMgr;

enum PtclResID
{
    
};

enum PtclDrawGroupID
{
    
};

class PtclMgr
{
    // createInstance()                             Address: 0x022AC738
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101CD3A8
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x022ADADC
    // SingletonDisposer_::sStaticDisposer          Address: 0x101CD3AC
    // SingletonDisposer_::vtbl                     Address: 0x10058B48
    SEAD_SINGLETON_DISPOSER(PtclMgr)

public:
    class PlayerNoSetter
    {
    public:
        PlayerNoSetter(s32 player_no)
            : mPrevPlayerNo(PtclMgr::instance()->mPlayerNo)
        {
            if (0 <= player_no && player_no < cPlayerNum)
                PtclMgr::instance()->mPlayerNo = player_no;
        }

        ~PlayerNoSetter()
        {
            PtclMgr::instance()->mPlayerNo = mPrevPlayerNo;
        }

    protected:
        s32 mPrevPlayerNo;
    };
    static_assert(sizeof(PlayerNoSetter) == 4);

public:
    // Address: 0x022AC634
    PtclMgr();
    // Address: 0x022AC854
    ~PtclMgr();

    // Address: 0x022AC7B8
    void killAllEmitter();

    // Address: 0x022ACE58
    s32 getEmitterSetGroupID(s32 set_id, u32 res_id = 0) const;

    // Address: 0x022ACF0C
    void prepare(sead::Heap* heap);

    // Address: 0x022AD370
    void enter();

    // Address: 0x022AD37C
    void areaEnter();
    // Address: 0x022AD434
    void areaExit();

    // Address: 0x022ACE84
    void validateCallback();
    // Address: 0x022AD468
    void invalidateCallback();

    // Address: 0x022AD4E0
    void calc(/* bool */);

    // Address: 0x022AD8BC
    void drawGroups(const agl::lyr::RenderInfo& render_info, PtclDrawGroupID group_min, PtclDrawGroupID group_max);

    // Address: 0x022AD948
    bool createEmitterSetID(nw::eft::Handle* handle, const sead::Matrix34f& mtx_rt, EffectLabel id);
    // Address: Deleted
    bool createEmitterSetID(nw::eft::Handle* handle, const sead::Vector3f& pos, EffectLabel id);

    // Address: 0x022AD930
    const PtclParam* getPtclParam(EffectLabel id) const;

    // Address: 0x022ADA08
    void setFrameBufferTexture(agl::TextureSampler* texture, f32 x_offset = 0.0f, f32 y_offset = 0.0f, f32 x_scale = 1.0f, f32 y_scale = 1.0f);

    void enableDraw()
    {
        mIsDrawDisable = false;
    }

    sead::ptcl::PtclSystem* getPtclSystem() const
    {
        return mPtclSystem;
    }

protected:
    // Address: 0x022AC8F8
    void setEmitterColor_(nw::eft::EmitterSet* emitter_set);
    // Address: 0x022AC984
    void setAllEmitterColor_(bool update_emitter = true);

    // Address: 0x022ACA44
    void drawOneGroupCore_(const agl::lyr::RenderInfo& render_info, s32 type, const sead::FixedPtrArray<nw::eft::EmitterInstance, 256>* emitters = nullptr);

protected:
    sead::ptcl::PtclSystem*                             mPtclSystem;
    PtclParallelExecuter*                               mParallelExecuter;
    PtclColorMgr*                                       mColorMgr;
    PtclParamMgr*                                       mParamMgr;
    sead::TList<LevelEffectBase*>                       mEffects;
    sead::FixedPtrArray<nw::eft::EmitterInstance, 256>  mEmitter1;
    sead::FixedPtrArray<nw::eft::EmitterInstance, 256>  mEmitter2;
    s32                                                 mPlayerNo;
    bool                                                mIsUseDisplayList;
    bool                                                mIsDrawDisable;
    bool                                                mIsUseParallel;

    friend class LevelEffect;
};
static_assert(sizeof(PtclMgr) == 0x84C, "PtclMgr size mismatch");
