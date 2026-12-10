#pragma once

#include <graphics/AnimModel.h>
#include <graphics/InterpolateRatio.h>

class InterpolateAnimModelBase : public AnimModel
{
public:
    static InterpolateAnimModelBase* create(
        ModelRes* mdl_res,
        Model* model,
        s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
        sead::Heap* heap = nullptr,
        const sead::PtrArray<ModelRes>* anim_mdl_res_array = nullptr
    );

    static InterpolateAnimModelBase* create(
        ModelRes* mdl_res,
        const sead::SafeString& name,
        s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
        Model::CullingMode culling_mode = Model::cCullingMode_Disable,
        sead::Heap* heap = nullptr
    );

    static InterpolateAnimModelBase* create(
        ModelRes* mdl_res,
        const sead::SafeString& name,
        s32 view_num,
        s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
        Model::CullingMode culling_mode,
        sead::Heap* heap = nullptr
    );

    static InterpolateAnimModelBase* create(
        const sead::SafeString& resource_key,
        const sead::SafeString& name,
        s32 skl_anim_num = 0, s32 tex_anim_num = 0, s32 shu_anim_num = 0, s32 vis_anim_num = 0, s32 sha_anim_num = 0,
        Model::CullingMode culling_mode = Model::cCullingMode_Disable,
        sead::Heap* heap = nullptr
    );

    static InterpolateAnimModelBase* create(
        const sead::SafeString& resource_key,
        const sead::SafeString& name,
        s32 view_num,
        s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
        Model::CullingMode culling_mode,
        sead::Heap* heap = nullptr
    );

public:
    // Address: 0x024DFBF0
    InterpolateAnimModelBase(Model* model, s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num);

    // Address: 0x024DFC78
    void initialize(ModelRes* mdl_res, const sead::PtrArray<ModelRes>* anim_mdl_res_array = nullptr, sead::Heap* heap = nullptr);

    /**
     * @brief Progress frame counters for all bound animations.
     * @note Order against @c calcInterpolate does not matter (they operate independently).
     * @par Address: 0x024DFC7C
     */
    void procFrame();

    /**
     * @brief Apply animations & do world-space calculations.
     * @note @c procFrame should be called at some point before this function.
     * @par Address: 0x024DFD04
     */
    void updateAll();

    /**
     * @brief Update current progress of the interpolate calculation.
     * @note Order against @c procFrame does not matter (they operate independently).
     * @par Address: 0x024DFC80
     */
    void calcInterpolate();
    
    void update(const sead::Vector3f& pos, const sead::Vector3u& rot, const sead::Vector3f& scale, bool animate = true)
    {
        sead::Matrix34f mtx;
        mtx.makeRTIdx(rot, pos);
        setRTMatrix(mtx);
        setScale(scale);
        updateAll();
        
        if (animate)
            calcInterpolate();
    }

    SkeletalAnimation* getCurSklAnim() const { return getSklAnim(mCurAnmIdx); }

    // Address: 0x024DFF9C
    void setAnim(
        ModelRes* mdl_res,
        const sead::SafeString& name,
        f32 blend_duration
    );

    // Address: 0x024DFFB4
    void setAnim(
        const sead::SafeString& name,
        f32 blend_duration,

        FrameControl::PlayMode mode = FrameControl::cPlayMode_Repeat,
        f32 rate = 1.0f,
        f32 frame = 0.0f
    );

    // Address: 0x024DFFC4
    void setAnim(
        const sead::SafeString& name,

        FrameControl::PlayMode mode = FrameControl::cPlayMode_Repeat,
        f32 rate = 1.0f,
        f32 frame = 0.0f
    );

protected:
    // Address: 0x024DFD38
    void setAnimInterpolateImpl_(
        ModelRes* mdl_res,
        const sead::SafeString& name,
        f32 blend_duration,

        FrameControl::PlayMode mode = FrameControl::cPlayMode_Repeat,
        f32 rate = 1.0f,
        f32 frame = 0.0f
    );

protected:
    InterpolateRatio mCalcRatio;
    u32              mCurAnmIdx;
};
static_assert(sizeof(InterpolateAnimModelBase) == 0x48, "InterpolateAnimModelBase size mismatch");

inline InterpolateAnimModelBase* InterpolateAnimModelBase::create(
    ModelRes* mdl_res,
    Model* model,
    s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
    sead::Heap* heap,
    const sead::PtrArray<ModelRes>* anim_mdl_res_array
)
{
    InterpolateAnimModelBase* blend_model = new (heap) InterpolateAnimModelBase(model, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num);
    blend_model->initialize(mdl_res, anim_mdl_res_array, heap);
    return blend_model;
}

inline InterpolateAnimModelBase* InterpolateAnimModelBase::create(
    ModelRes* mdl_res,
    const sead::SafeString& name,
    s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
    Model::CullingMode culling_mode,
    sead::Heap* heap
)
{
    Model* model = Model::create(mdl_res, name, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, culling_mode, heap);
    return create(mdl_res, model, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, heap);
}

inline InterpolateAnimModelBase* InterpolateAnimModelBase::create(
    ModelRes* mdl_res,
    const sead::SafeString& name,
    s32 view_num,
    s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
    Model::CullingMode culling_mode,
    sead::Heap* heap
)
{
    Model* model = Model::createEx(mdl_res, name, view_num, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, culling_mode, heap);
    return create(mdl_res, model, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, heap);
}

inline InterpolateAnimModelBase* InterpolateAnimModelBase::create(
    const sead::SafeString& resource_key,
    const sead::SafeString& name,
    s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
    Model::CullingMode culling_mode,
    sead::Heap* heap
)
{
    ModelRes* mdl_res = ModelResMgr::instance()->getModelRes(resource_key);
    return create(mdl_res, name, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, culling_mode, heap);
}

inline InterpolateAnimModelBase* InterpolateAnimModelBase::create(
    const sead::SafeString& resource_key,
    const sead::SafeString& name,
    s32 view_num,
    s32 skl_anim_num, s32 tex_anim_num, s32 shu_anim_num, s32 vis_anim_num, s32 sha_anim_num,
    Model::CullingMode culling_mode,
    sead::Heap* heap
)
{
    ModelRes* mdl_res = ModelResMgr::instance()->getModelRes(resource_key);
    return create(mdl_res, name, view_num, skl_anim_num, tex_anim_num, shu_anim_num, vis_anim_num, sha_anim_num, culling_mode, heap);
}

typedef InterpolateAnimModelBase InterpolateAnimModel;
