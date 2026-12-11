#pragma once

#include <graphics/Animation.h>
#include <graphics/Material.h>
#include <graphics/RenderObj.h>
#include <graphics/RenderObjLayer.h>

#include <geom/seadSphere.h>
#include <heap/seadDisposer.h>
#include <shadow/aglDepthShadow.h>

class ModelRes;
class SkeletalAnimation;
class TexturePatternAnimation;
class ShaderParamAnimation;
class VisibilityAnimation;
class ShapeAnimation;

// vtbl Address: 0x100BC908
class Model : public RenderObj, public sead::IDisposer
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9D08
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9F9C
    SEAD_RTTI_OVERRIDE(Model, RenderObj)

public:
    enum CullingMode
    {
        cCullingMode_Disable,
        cCullingMode_Enable,
        cCullingMode_EnableSubBounding
    };

public:
    // Address: 0x024EE440
    static Model* create(ModelRes* res, const sead::SafeString& name, s32 num_skl_anim, s32 num_tex_anim, s32 num_shu_anim, s32 num_vis_anim, s32 num_sha_anim, Model::CullingMode culling_mode, sead::Heap* heap);
    // Address: 0x024EE320
    static Model* createEx(ModelRes* res, const sead::SafeString& name, s32 num_view, s32 num_skl_anim, s32 num_tex_anim, s32 num_shu_anim, s32 num_vis_anim, s32 num_sha_anim, Model::CullingMode culling_mode, sead::Heap* heap);

public:
    // Address: 0x024EE298
    Model();
    // Address: 0x024EE230
    ~Model() override;

    virtual void updateAnimation() = 0;
    virtual void updateWorldMatrix() = 0;
    virtual void setRTMatrix(const sead::Matrix34f& mtx) = 0;
    virtual const sead::Matrix34f& getRTMatrix() const = 0;
    virtual void setScale(const sead::Vector3f& scale) = 0;
    virtual const sead::Vector3f& getScale() const = 0;
    virtual bool isOpa() const = 0;
    virtual bool isXlu() const = 0;
    virtual s32 getNodeIndex(const sead::SafeString& name) const = 0;
    virtual const char* getNodeName(s32 index) const = 0;
    virtual u32 getNodeNum() const = 0;
    virtual void setNodeLocalMatrix(s32 index, const sead::Matrix34f& rt, const sead::Vector3f& scale) = 0;
    virtual void getNodeLocalMatrix(s32 index, sead::Matrix34f* rt, sead::Vector3f* scale) const = 0;
    virtual void setNodeWorldMatrix(s32 index, const sead::Matrix34f& mtx) = 0;
    virtual void getNodeWorldMatrix(s32 index, sead::Matrix34f* mtx) const = 0;
    virtual void setNodeVisibility(s32 index, bool visibility) = 0;
    virtual bool isNodeVisible(s32 index) const = 0;
    virtual u32 getMaterialNum() const = 0;
    virtual s32 getMaterialIndex(const sead::SafeString& name) const = 0;
    virtual const char* getMaterialName(s32 index) const = 0;
    virtual Material* getMaterial(s32 index) = 0;
    virtual void setMaterialVisibility(s32 index, bool visibility) = 0;
    virtual bool isMaterialVisible(s32 index) const = 0;
    virtual s32 getShapeNum() const = 0;
    virtual bool isBoundingEnable() const = 0;
    virtual const sead::Sphere3f& getModelBoundingSphere() const = 0;
    virtual void entryModelBoundingToDepthShadow(agl::sdw::DepthShadow* depth_shadow, const RenderObjLayerBase* shadow_layer, const RenderObjScene* render_scene) = 0;
    virtual sead::SafeString getModelName() const = 0;
    virtual void setAnmWeight(s32 index, f32 weight) = 0;
    virtual f32 getAnmWeight(s32 index) const = 0;
    virtual void bindSkeletalAnimation(s32 index, SkeletalAnimation* anim) = 0;
    virtual void bindTexturePatternAnimation(s32 index, TexturePatternAnimation* anim) = 0;
    virtual void bindShaderParamAnimation(s32 index, ShaderParamAnimation* anim) = 0;
    virtual void bindVisibilityAnimation(s32 index, VisibilityAnimation* anim) = 0;
    virtual void bindShapeAnimation(s32 index, ShapeAnimation* anim) = 0;
    virtual SkeletalAnimation* const* getSkeletalAnimBuffer() = 0;
    virtual TexturePatternAnimation* const* getTexturePatternAnimBuffer() = 0;
    virtual ShaderParamAnimation* const* getShaderParamAnimBuffer() = 0;
    virtual VisibilityAnimation* const* getVisibilityAnimBuffer() = 0;
    virtual ShapeAnimation* const* getShapeAnimBuffer() = 0;

    /**
     * @param mtx Output matrix to store SRT.
     * @par Address: 0x024EE49C
     */
    void getNodeLocalMatrix(s32 index, sead::Matrix34f* mtx) const;

    s32 getOpaRenderPass() const { return mOpaRenderPass; }
    s32 getXluRenderPass() const { return mXluRenderPass; }

    void setOpaRenderPass(s32 index) { mOpaRenderPass = index; }
    void setXluRenderPass(s32 index) { mXluRenderPass = index; }

protected:
    s32 mOpaRenderPass;
    s32 mXluRenderPass;
};
static_assert(sizeof(Model) == 0x28, "Model size mismatch");
