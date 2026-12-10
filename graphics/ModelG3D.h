#pragma once

#include <graphics/LightMapMgr.h>
#include <graphics/MaterialG3D.h>
#include <graphics/Model.h>
#include <graphics/ShaderParamAnimation.h>
#include <graphics/ShapeAnimation.h>
#include <graphics/SkeletalAnimation.h>
#include <graphics/TexturePatternAnimation.h>
#include <graphics/VisibilityAnimation.h>

#include <common/aglDisplayList.h>
#include <common/aglShaderProgramArchive.h>
#include <common/aglUniformBlock.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <g3d/aglModelEx.h>
#include <math/seadBoundBox.h>

#include <nw/g3d/g3d_SkeletalAnimObj.h>
#include <nw/g3d/g3d_ShapeObj.h>

class CustomFrustum;

/*
ModelG3D::changeTextureRes(sead::SafeStringBase<char> const&, nn::gfx::ResTexture*)
ModelG3D::invalidateMaterialDL()
*/

// vtbl Address: 0x100BCF30
class ModelG3D : public Model
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9F78
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101E9FA0
    SEAD_RTTI_OVERRIDE(ModelG3D, Model)

public:
    enum RenderFlag
    {
        cRenderFlag_DrawOpa         = 1 << 0,
        cRenderFlag_DrawXlu         = 1 << 1,
        cRenderFlag_DrawOpaAtXlu    = 1 << 2,
        cRenderFlag_DrawXluAtOpa    = 1 << 3,

        cRenderFlag_Default = cRenderFlag_DrawOpa | cRenderFlag_DrawXlu,
        cRenderFlag_DrawAllAtOpa = cRenderFlag_DrawOpa | cRenderFlag_DrawXluAtOpa,
        cRenderFlag_DrawAllAtXlu = cRenderFlag_DrawOpaAtXlu | cRenderFlag_DrawXlu
    };

    struct ShaderAssign
    {
        void initialize(const agl::ShaderProgram* program)
        {
            shader_program = program;

            env_location.setName("MdlEnvView");
            mtx_location.setName("MdlMtx");
            shp_location.setName("Shp");
            mat_location.setName("Mat");
            sdw_location.setName("cShadowMap");
            rfl_location.setName("cReflectionMap");

            updateLocation();
        }

        void updateLocation()
        {
            if (shader_program)
            {
                env_location.search(*shader_program);
                mtx_location.search(*shader_program);
                shp_location.search(*shader_program);
                mat_location.search(*shader_program);
                sdw_location.search(*shader_program);
                rfl_location.search(*shader_program);
            }
        }

        const agl::ShaderProgram*   shader_program;
        agl::UniformBlockLocation   env_location;
        agl::UniformBlockLocation   mtx_location;
        agl::UniformBlockLocation   shp_location;
        agl::UniformBlockLocation   mat_location;
        agl::SamplerLocation        sdw_location;
        agl::SamplerLocation        rfl_location;
    };
    static_assert(sizeof(ShaderAssign) == 0x64);

    struct RenderSet
    {
        s32                         shape_idx;
        s32                         priority;
        sead::BitFlag32             flag;
        s32                         polygon_offset;
        mutable agl::DisplayList    attrib_dl;
        mutable agl::DisplayList    mat_dl;
    };
    static_assert(sizeof(RenderSet) == 0x30, "ModelG3D::RenderSet size mismatch");

    struct LightMapAssign
    {
        void clear()
        {
            sead::MemUtil::fill(idx_lghtmap, u8(-1), sizeof(idx_lghtmap));
            sead::MemUtil::fill(idx_sampler, u8(-1), sizeof(idx_sampler));
        }

        s32 idx_lghtmap[LightMapMgr::cLightMapNum];
        s32 idx_sampler[LightMapMgr::cLightMapNum];
    };
    static_assert(sizeof(LightMapAssign) == 0x10, "ModelG3D::LightMapAssign size mismatch");

    struct Shape
    {
        agl::UniformBlock                       uniform_block; // Shp
        LightMapAssign                          light_map;
        sead::Buffer<nw::g3d::fnd::GfxBuffer>   vtx_buffer;
    };
    static_assert(sizeof(Shape) == 0x2C);

    struct RenderContext
    {
        s32                         view_index;
        const sead::Matrix34f*      view_mtx;
        const sead::Matrix44f*      proj_mtx;
        const agl::ShaderProgram*   shader_program;
        ShaderAssign*               shader_assign;
        s32                         material_index;
        bool                        draw_shape;
        bool                        draw_reflection;
        agl::ShaderMode             shader_mode;
        s32                         polygon_offset;
        const CustomFrustum*        cull_frustum;
    };
    static_assert(sizeof(RenderContext) == 0x28, "ModelG3D::RenderContext size mismatch");

    enum SamplerSlot
    {
        cSamplerSlot_LightMap_0 = 12,
        cSamplerSlot_ReflectionMap = cSamplerSlot_LightMap_0 + LightMapMgr::cLightMapNum,
        cSamplerSlot_ShadowMap
    };
    static_assert(cSamplerSlot_ReflectionMap == 14);

    enum ShapeFlag
    {
        cShapeFlag_Visible       = 1 << 0,
        cShapeFlag_HasReflection = 1 << 1,
        cShapeFlag_HasShadowCast = 1 << 2
    };

protected:
    class BoundingFlagArray
    {
    public:
        BoundingFlagArray()
        {
            resetAll();
        }

        void set(s32 index, bool enable)
        {
            if (index >= 32*10)
                return;

            if (enable)
                mBuffer[index >> 5] |= 1 << (index & 0x1f);
            else
                mBuffer[index >> 5] &= ~(1 << (index & 0x1f));
        }

        bool get(s32 index) const
        {
            return mBuffer[index >> 5] & 1 << (index & 0x1f);
        }

        bool any() const
        {
            for (s32 i = 0; i < 10; i++)
                if (mBuffer[i] != 0)
                    return true;

            return false;
        }

        void setAll()
        {
            // ???
            sead::MemUtil::fill(mBuffer.getBufferPtr(), u8(-1), sizeof(sead::BitFlag32) * 9);
            // ??????
            mBuffer[9] = u32(-1);
        }

        void resetAll()
        {
            sead::MemUtil::fillZero(mBuffer.getBufferPtr(), sizeof(mBuffer));
        }

    protected:
        sead::UnsafeArray<u32, 10>  mBuffer;
    };
    static_assert(sizeof(BoundingFlagArray) == 0x28);

public:
    // Address: 0x024F301C
    // Calculates the drawing resources for skeleton matrices, shapes and materials
    void updateGPUBufferGlobal() override;

    // Address: 0x024F30DC
    // Updates buffers for the GPU
    void updateGPUBuffer(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_scene) override;

    void calcView(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_scene) override
    {
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    // Notes:
    // 1. Shadow-only shapes and reflection-only shapes are always invisible
    // 2. Shadow casting for a shape is automatically enabled if "shadow_cast" is not present in its material's render info

    // Address: 0x024F3884
    void drawOpa(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_scene) override;
    // Address: 0x024F398C
    void drawXlu(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_scene) override;

    /**
     * @brief Draws the shadow of shadow-casting shapes.
     * @par Address: 0x024F3A94
     */
    void drawShadowOpa(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_scene) override;

    /**
     * @brief Draws the reflection on opaque shapes.
     * @par Address: 0x024F3D64
     */
    void drawReflectionOpa(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_scene) override;
    
    /**
     * @brief Draws the reflection on translucent shapes.
     * @par Address: 0x024F3E6C
     */
    void drawReflectionXlu(s32 view_index, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const RenderObjScene* render_scene) override;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    bool hasShadowCaster() const override
    {
        return mShapeFlag.isOn(4);
    }

public:
    // Address: 0x024F0800
    ModelG3D();
    // Address: 0x024F078C
    ~ModelG3D() override;

    // Address: 0x024F4094
    void updateAnimation() override;
    // Address: 0x024F4518
    void updateWorldMatrix() override;

    void setRTMatrix(const sead::Matrix34f& mtx) override
    {
        mRTMatrix = mtx;
        mBoundingEnableFlag.set(1 << 1);
    }

    const sead::Matrix34f& getRTMatrix() const override
    {
        return mRTMatrix;
    }

    void setScale(const sead::Vector3f& scale) override
    {
        mScale = scale;
        mBoundingEnableFlag.set(1 << 1);
    }

    const sead::Vector3f& getScale() const override
    {
        return mScale;
    }

    // Address: 0x024F3F74
    bool isOpa() const override;
    // Address: 0x024F3FD0
    bool isXlu() const override;

    // Address: 0x024F476C
    s32 getNodeIndex(const sead::SafeString& name) const override;
    // Address: 0x024F47D8
    const char* getNodeName(s32 index) const override;
    // Address: 0x024F4820
    u32 getNodeNum() const override;

    // Address: 0x024F4628
    void setNodeLocalMatrix(s32 index, const sead::Matrix34f& rt, const sead::Vector3f& scale) override;
    // Address: 0x024F46A4
    void getNodeLocalMatrix(s32 index, sead::Matrix34f* rt = nullptr, sead::Vector3f* scale = nullptr) const override;

    // Address: 0x024F4724
    void setNodeWorldMatrix(s32 index, const sead::Matrix34f& mtx) override;
    // Address: 0x024F4748
    void getNodeWorldMatrix(s32 index, sead::Matrix34f* mtx) const override;

    // Address: 0x024F4B3C
    void setNodeVisibility(s32 index, bool visibility) override;
    // Address: Deleted
    bool isNodeVisible(s32 index) const override;

    // Address: 0x024F4A54
    u32 getMaterialNum() const override;
    // Address: 0x024F4A5C
    s32 getMaterialIndex(const sead::SafeString& name) const override;
    // Address: 0x024F4AC8
    const char* getMaterialName(s32 index) const override;

    Material* getMaterial(s32 index) override
    {
        return mMaterial[index];
    }

    // Address: 0x024F4B0C
    void setMaterialVisibility(s32 index, bool visibility) override;
    // Address: Deleted
    bool isMaterialVisible(s32 index) const override;

    s32 getShapeNum() const override // deleted
    {
        return mShape.size();
    }

    bool isBoundingEnable() const override
    {
        return mBoundingEnableFlag.isOn(1 << 0);
    }

    const sead::Sphere3f& getModelBoundingSphere() const override
    {
        return mBounding;
    }

    // Address: 0x024F4B6C
    void entryModelBoundingToDepthShadow(agl::sdw::DepthShadow* depth_shadow, const RenderObjLayerBase* shadow_layer, const RenderObjScene* render_scene) override;

    sead::SafeString getModelName() const override
    {
        return mModelEx.GetResource()->GetName();
    }

    void setAnmWeight(s32 index, f32 weight) override
    {
        mAnmWeight[index] = weight;
    }

    f32 getAnmWeight(s32 index) const override // deleted
    {
        return mAnmWeight[index];
    }

    // Address: 0x024F4830
    void bindSkeletalAnimation(s32 index, SkeletalAnimation* anim) override;
    // Address: 0x024F489C
    void bindTexturePatternAnimation(s32 index, TexturePatternAnimation* anim) override;
    // Address: 0x024F4910
    void bindShaderParamAnimation(s32 index, ShaderParamAnimation* anim) override;
    // Address: 0x024F497C
    void bindVisibilityAnimation(s32 index, VisibilityAnimation* anim) override;
    // Address: 0x024F49E8
    void bindShapeAnimation(s32 index, ShapeAnimation* anim) override;

    SkeletalAnimation* const* getSkeletalAnimBuffer() override
    {
        return mSklAnim.getBufferPtr();
    }

    TexturePatternAnimation* const* getTexturePatternAnimBuffer() override
    {
        return mTexAnim.getBufferPtr();
    }

    ShaderParamAnimation* const* getShaderParamAnimBuffer() override
    {
        return mShuAnim.getBufferPtr();
    }

    VisibilityAnimation* const* getVisibilityAnimBuffer() override
    {
        return mVisAnim.getBufferPtr();
    }

    ShapeAnimation* const* getShapeAnimBuffer() override
    {
        return mShaAnim.getBufferPtr();
    }

    u32 getSkeletalAnimBufferSize() const
    {
        return mSklAnim.size();
    }

    u32 getTexturePatternAnimBufferSize() const
    {
        return mTexAnim.size();
    }

    u32 getShaderParamAnimBufferSize() const
    {
        return mShuAnim.size();
    }

    u32 getVisibilityAnimBufferSize() const
    {
        return mVisAnim.size();
    }

    u32 getShapeAnimBufferSize() const
    {
        return mShaAnim.size();
    }

    // Address: 0x024F1860
    void initialize(nw::g3d::res::ResModel* res_model, const agl::ShaderProgramArchive* shader_archive, s32 num_view, s32 num_skl_anim, s32 num_tex_anim, s32 num_shu_anim, s32 num_vis_anim, s32 num_sha_anim, CullingMode culling_mode, sead::Heap* heap);

    agl::g3d::ModelEx* getModelEx() { return &mModelEx; }
    const agl::g3d::ModelEx* getModelEx() const { return &mModelEx; }

    Shape& getShape(s32 index) { return mShape[index]; }
    const Shape& getShape(s32 index) const { return mShape[index]; }

    sead::BitFlag32& getRenderFlag() { return mRenderFlag; }
    const sead::BitFlag32& getRenderFlag() const { return mRenderFlag; }

    // Address: 0x024F0FE0
    void activateMaterial_(const agl::g3d::ModelShaderAssign& shader_assign, const nw::g3d::MaterialObj* material, const LightMapAssign* light_map) const;

    // Address: 0x024F50D8
    void setDisplayListDirty();

    // Address: Deleted
    void genMessage(sead::hostio::Context*);
    // Address: Deleted
    void listenPropertyEvent(const sead::hostio::PropertyEvent*);
    // Address: Deleted
    void listenNodeEvent(sead::hostio::NodeEvent*);

protected:
    // Address: 0x024F0B70
    void initializeShapeBound_(s32 num_view, sead::Heap* heap);
    // Address: 0x024F1098
    void updateRenderInfo_(RenderSet* render_set, const nw::g3d::MaterialObj* material, const nw::g3d::ShapeObj* shape);
    // Address: 0x024F1850
    static s32 updatePrioritySortFunc_(const RenderSet* a, const RenderSet* b);
    // Address: 0x024F0C9C
    void calcBounding_();
    // Address: 0x024F2CEC
    void composeShapeAnimation_(s32 shape_index);
    // Address: 0x024F402C
    static void setBoundingFlagArray_(BoundingFlagArray& flag_array, const SkeletalAnimation& anim);

    // Address: 0x024F37B4
    void drawRenderSetOpa_(RenderContext& render_context, const RenderObjScene* render_scene);
    // Address: 0x024F381C
    void drawRenderSetXlu_(RenderContext& render_context, const RenderObjScene* render_scene);

    // Address: 0x024F30E8
    void drawRenderSet_(RenderContext& render_context, const RenderSet& render_set, const RenderObjScene* render_scene);

protected:
    agl::g3d::ModelEx                               mModelEx;
    nw::g3d::SkeletalAnimBlender                    mSklAnimBlender;
    sead::Buffer<SkeletalAnimation*>                mSklAnim;
    sead::Buffer<TexturePatternAnimation*>          mTexAnim;
    sead::Buffer<ShaderParamAnimation*>             mShuAnim;
    sead::Buffer<VisibilityAnimation*>              mVisAnim;
    sead::Buffer<ShapeAnimation*>                   mShaAnim;
    void*                                           mBuffer;
    void*                                           mBlockBuffer;
    size_t                                          mBlockBufferSize;
    void*                                           mSklAnimBlenderBuffer;
    sead::Buffer<f32>                               mAnmWeight;
    sead::PtrArray<RenderSet>                       mOpaRenderSet;
    sead::PtrArray<RenderSet>                       mXluRenderSet;
    sead::Buffer<ShaderAssign>                      mShaderAssign;
    sead::Buffer<MaterialG3D*>                      mMaterial;
    sead::Buffer<Shape>                             mShape;
    sead::Matrix34f                                 mRTMatrix;
    sead::Vector3f                                  mScale;
    u8                                              _128;
    sead::BitFlag32                                 mRenderFlag;
    sead::BitFlag32                                 mBoundingEnableFlag;
    sead::Buffer< sead::Buffer<sead::BitFlag32> >   mViewShapeShadowFlagBuffer;
    sead::Sphere3f                                  mBounding;
    sead::BoundBox3f*                               mSubBounding;
    sead::BitFlag32                                 mShapeFlag; ///< See @c ModelG3D::ShapeFlag
    BoundingFlagArray                               mBoundingFlagArray;
    BoundingFlagArray                               mSubBoundingFlagArray;
    sead::BitFlag32                                 mViewDepthShadowEnableFlag;
    bool                                            mDisplayListDirty;
};
static_assert(sizeof(ModelG3D) == 0x1AC, "ModelG3D size mismatch");
