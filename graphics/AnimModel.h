#pragma once

#include <graphics/Model.h>
#include <graphics/ModelResMgr.h>
#include <graphics/Renderer.h>
#include <graphics/SkeletalAnimation.h>
#include <graphics/TexturePatternAnimation.h>
#include <graphics/ShaderParamAnimation.h>
#include <graphics/VisibilityAnimation.h>
#include <graphics/ShapeAnimation.h>

#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <heap/seadHeap.h>

class ModelRes;

class AnimModelBase
{
public:
    static AnimModelBase* create(
        ModelRes* mdl_res,
        Model* model,
        s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
        sead::Heap* heap = nullptr,
        const sead::PtrArray<ModelRes>* anim_mdl_res_array = nullptr
    );

    static AnimModelBase* create(
        ModelRes* mdl_res,
        const sead::SafeString& name,
        s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
        Model::CullingMode culling_mode = Model::cCullingMode_Disable,
        sead::Heap* heap = nullptr,
        const sead::PtrArray<ModelRes>* anim_mdl_res_array = nullptr
    );

    static AnimModelBase* create(
        ModelRes* mdl_res,
        const sead::SafeString& name,
        s32 view_num,
        s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
        Model::CullingMode culling_mode,
        sead::Heap* heap = nullptr,
        const sead::PtrArray<ModelRes>* anim_mdl_res_array = nullptr
    );

    static AnimModelBase* create(
        const sead::SafeString& resource_key,
        const sead::SafeString& name,
        s32 skl_anim_num = 0, s32 tex_anim_num = 0, s32 shu_anim_num = 0, s32 vis_anim_num = 0, s32 sha_anim_num = 0,
        Model::CullingMode culling_mode = Model::cCullingMode_Disable,
        sead::Heap* heap = nullptr,
        const sead::PtrArray<ModelRes>* anim_mdl_res_array = nullptr
    );

    static AnimModelBase* create(
        const sead::SafeString& resource_key,
        const sead::SafeString& name,
        s32 view_num,
        s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
        Model::CullingMode culling_mode,
        sead::Heap* heap = nullptr,
        const sead::PtrArray<ModelRes>* anim_mdl_res_array = nullptr
    );

public:
    // Address: 0x024D4798
    AnimModelBase(Model* model, s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num);

    Model* getModel() const { return mModel; }
    ModelRes* getModelResource() const { return mModelRes; }
    
    void draw() const { Renderer::instance()->drawModel(mModel); }
    void setRTMatrix(const sead::Matrix34f& rt) { mModel->setRTMatrix(rt); }
    void setScale(const sead::Vector3f& scale) { mModel->setScale(scale); }
    
    void update(const sead::Vector3f& pos, const sead::Vector3u& rot, const sead::Vector3f& scale, bool animate = true)
    {
        sead::Matrix34f mtx;
        mtx.makeRTIdx(rot, pos);
        setRTMatrix(mtx);
        setScale(scale);

        if (animate)
            procFrame();

        updateAll();
    }

    SkeletalAnimation*          getSklAnim(u32 index) const { return mSklAnim[index]; }
    TexturePatternAnimation*    getTexAnim(u32 index) const { return mTexAnim[index]; }
    ShaderParamAnimation*       getShuAnim(u32 index) const { return mShuAnim[index]; }
    VisibilityAnimation*        getVisAnim(u32 index) const { return mVisAnim[index]; }
    ShapeAnimation*             getShaAnim(u32 index) const { return mShaAnim[index]; }

    // Address: 0x24D4ED4
    void setAnim(s32 idx, const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f);

    void setAnim(const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f) { setAnim(0, name, mode, rate, frame); }
    void setSklAnim(const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f) { setAnim(0, name, mode, rate, frame); }
    void setSklAnim(s32 idx, const sead::SafeString& name) { mSklAnim[idx]->setRes(mModelRes, name); }
    void setSklAnim(const sead::SafeString& name) { setSklAnim(0, name); }

    void setTexAnim(s32 idx, const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f)
    {
        TexturePatternAnimation* anim = mTexAnim[idx];
        anim->setRes(mModelRes, name);
        anim->getFrameControl().set(mode, rate, frame);
    }
    void setTexAnim(const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f) { setTexAnim(0, mode, rate, frame); }
    void setTexAnim(s32 idx, const sead::SafeString& name) { mTexAnim[idx]->setRes(mModelRes, name); }
    void setTexAnim(const sead::SafeString& name) { setTexAnim(0, name); }

    void setColorAnim(s32 idx, const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f)
    {
        ShaderParamAnimation* anim = mShuAnim[idx];
        anim->setResColor(mModelRes, name);
        anim->getFrameControl().set(mode, rate, frame);
    }
    void setColorAnim(const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f) { setColorAnim(0, mode, rate, frame); }
    void setColorAnim(s32 idx, const sead::SafeString& name) { mShuAnim[idx]->setResColor(mModelRes, name); }
    void setColorAnim(const sead::SafeString& name) { setColorAnim(0, name); }

    void setTexSrtAnim(s32 idx, const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f)
    {
        ShaderParamAnimation* anim = mShuAnim[idx];
        anim->setResTexSrt(mModelRes, name);
        anim->getFrameControl().set(mode, rate, frame);
    }
    void setTexSrtAnim(const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f) { setTexSrtAnim(0, name, mode, rate, frame); }
    void setTexSrtAnim(s32 idx, const sead::SafeString& name) { mShuAnim[idx]->setResTexSrt(mModelRes, name); }
    void setTexSrtAnim(const sead::SafeString& name) { setTexSrtAnim(0, name); }

    void setBoneVisAnim(s32 idx, const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f)
    {
        VisibilityAnimation* anim = mVisAnim[idx];
        anim->setRes(mModelRes, name);
        anim->getFrameControl().set(mode, rate, frame);
    }
    void setBoneVisAnim(const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f) { setBoneVisAnim(0, name, mode, rate, frame); }
    void setBoneVisAnim(s32 idx, const sead::SafeString& name) { mVisAnim[idx]->setRes(mModelRes, name); }
    void setBoneVisAnim(const sead::SafeString& name) { setBoneVisAnim(0, name); }

    void setShapeAnim(s32 idx, const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f)
    {
        ShapeAnimation* anim = mShaAnim[idx];
        anim->setRes(mModelRes, name);
        anim->getFrameControl().set(mode, rate, frame);
    }
    void setShapeAnim(const sead::SafeString& name, FrameControl::PlayMode mode, f32 rate = 1.0f, f32 frame = 0.0f) { setShapeAnim(0, name, mode, rate, frame); }
    void setShapeAnim(s32 idx, const sead::SafeString& name) { mShaAnim[idx]->setRes(mModelRes, name); }
    void setShapeAnim(const sead::SafeString& name) { setShapeAnim(0, name); }

    // Address: 0x024D49A0
    void initialize(ModelRes* mdl_res, const sead::PtrArray<ModelRes>* anim_mdl_res_array = nullptr, sead::Heap* heap = nullptr);

    /**
     * @brief Progress frame counters for all bound animations.
     * @par Address: 0x024D4D20
     */
    void procFrame();

    /**
     * @brief Apply animations & do world-space calculations.
     * @note @c procFrame should be called at some point before this function.
     * @par Address: 0x024D4E84
     */
    void updateAll();

protected:
    Model*                                  mModel;
    ModelRes*                               mModelRes;
    sead::Buffer<SkeletalAnimation*>        mSklAnim;
    sead::Buffer<TexturePatternAnimation*>  mTexAnim;
    sead::Buffer<ShaderParamAnimation*>     mShuAnim;
    sead::Buffer<VisibilityAnimation*>      mVisAnim;
    sead::Buffer<ShapeAnimation*>           mShaAnim;
};
static_assert(sizeof(AnimModelBase) == 0x30, "AnimModelBase size mismatch");

inline AnimModelBase* AnimModelBase::create(
    ModelRes* mdl_res,
    Model* model,
    s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
    sead::Heap* heap,
    const sead::PtrArray<ModelRes>* anim_mdl_res_array
)
{
    AnimModelBase* anim_model = new (heap) AnimModelBase(model, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num);
    anim_model->initialize(mdl_res, anim_mdl_res_array, heap);
    return anim_model;
}

inline AnimModelBase* AnimModelBase::create(
    ModelRes* mdl_res,
    const sead::SafeString& name,
    s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
    Model::CullingMode culling_mode,
    sead::Heap* heap,
    const sead::PtrArray<ModelRes>* anim_mdl_res_array
)
{
    Model* model = Model::create(mdl_res, name, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, culling_mode, heap);
    return create(mdl_res, model, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, heap, anim_mdl_res_array);
}

inline AnimModelBase* AnimModelBase::create(
    ModelRes* mdl_res,
    const sead::SafeString& name,
    s32 view_num,
    s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
    Model::CullingMode culling_mode,
    sead::Heap* heap,
    const sead::PtrArray<ModelRes>* anim_mdl_res_array
)
{
    Model* model = Model::createEx(mdl_res, name, view_num, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, culling_mode, heap);
    return create(mdl_res, model, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, heap, anim_mdl_res_array);
}

inline AnimModelBase* AnimModelBase::create(
    const sead::SafeString& resource_key,
    const sead::SafeString& name,
    s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
    Model::CullingMode culling_mode,
    sead::Heap* heap,
    const sead::PtrArray<ModelRes>* anim_mdl_res_array
)
{
    ModelRes* mdl_res = ModelResMgr::instance()->getModelRes(resource_key);
    return create(mdl_res, name, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, culling_mode, heap, anim_mdl_res_array);
}

inline AnimModelBase* AnimModelBase::create(
    const sead::SafeString& resource_key,
    const sead::SafeString& name,
    s32 view_num,
    s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
    Model::CullingMode culling_mode,
    sead::Heap* heap,
    const sead::PtrArray<ModelRes>* anim_mdl_res_array
)
{
    ModelRes* mdl_res = ModelResMgr::instance()->getModelRes(resource_key);
    return create(mdl_res, name, view_num, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, culling_mode, heap, anim_mdl_res_array);
}

typedef AnimModelBase AnimModel;
