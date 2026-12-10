#pragma once

#include <common/aglShaderProgramArchive.h>
#include <common/aglTextureSampler.h>
#include <heap/seadHeap.h>
#include <math/seadMatrix.h>

#include <nn/ffl.h>

/*
Mii::ShaderProgram::initializeVertexState_(sead::Heap*)
Mii::ShaderProgram::initializeParam_()

Mii::ShaderProgram::setupLightMap_(agl::DrawContext*)

Mii::ShaderProgram::drawOpa(agl::DrawContext*)
Mii::ShaderProgram::renderParts_(agl::DrawContext*, nn::mii::DrawParam const*, int)
Mii::ShaderProgram::drawXlu(agl::DrawContext*)
Mii::ShaderProgram::activateVertexAttibute_(agl::DrawContext*, nn::mii::DrawParam const*, int) const
*/

class RenderObjScene;

namespace Mii {

class Model;

class ExMatColor : public sead::Color4f
{
    
};

class ShaderProgram
{
public:
    enum Uniform
    {
        cUniform_Proj = 0,
        cUniform_MV,
        cUniform_IT,    // Inverse transpose of MV
        cUniform_Mode,
        cUniform_Const0,
        cUniform_Const1,
        cUniform_Const2,
        cUniform_LightEnable,
        cUniform_LightDir,
        cUniform_LightAmbient,
        cUniform_LightDiffuse,
        cUniform_LightSpecular,
        cUniform_MaterialAmbient,
        cUniform_MaterialDiffuse,
        cUniform_MaterialSpecular,
        cUniform_MaterialSpecularPower,
        cUniform_MaterialSpecularMode,
        cUniform_RimColor,
        cUniform_RimPower,
        cUniform_SpecularMask,
        cUniform_IsFaceMask,
        cUniform_ExLightRegColor,
        cUniform_ExDarkRegColor,
        cUniform_LightmapEnable,
        cUniform_FogColor,
        cUniform_FogStart,
        cUniform_FogStartEndInv,
        cUniform_FogDir,
        cUniform_Num
    };
    static_assert(cUniform_Num == 28);

    enum Sampler
    {
        cSampler_Texture,
        cSampler_Lightmap01p,
        cSampler_Lightmap02p,
        cSampler_Num
    };
    static_assert(cSampler_Num == 3);

public:
    // Address: 0x024EA2A4
    ShaderProgram();
    // Address: 0x024EA33C
    ~ShaderProgram();

    // Address: 0x024EA39C
    static void setupShaderLocation(agl::ShaderProgramArchive* archive, sead::Heap* heap);

    // Address: 0x024EB448
    void prepare(sead::Heap* heap = nullptr);

    void setModel(Mii::Model* model)
    {
        mModel = model;
    }

    // Address: 0x024EB8AC
    void setCallback() const;

    // Address: 0x024EB8B4
    void activate();

    // Address: 0x024EB8F4
    void setupMatrixUniform(/* agl::DrawContext*, */ const sead::Matrix34f& model_mtx, const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx);
    // Address: 0x024EBA4C
    void setupMaterialColorUniform(/* agl::DrawContext*, */ const ExMatColor& color);
    // Address: 0x024EBB20
    void setupLightMapEnableUniform(/* agl::DrawContext*, */ bool enable);
    // Address: 0x024EBB98
    void setupFog(/* agl::DrawContext*, */ const RenderObjScene* render_mgr);

    // Address: 0x024EA654
    static void setCulling(FFLCullMode mode);

protected:
    // Address: 0x024EA4D4
    void initializeParam_();

    // Address: 0x024EA9B0
    void setupLight_(/* agl::DrawContext* */);
    // Address: 0x024EA6A0
    void setupMaterial_(/* agl::DrawContext*, */ const FFLDrawParam& draw_param);
    // Address: 0x024EAB90
    void setupRim_();

    // Address: 0x024EAC74
    void draw_(const FFLDrawParam& draw_param);
    // Address: 0x024EB304
    static void drawCallback_(void* obj, const FFLDrawParam& draw_param);

    // Address: 0x024EB308
    void setMatrix_(const Mat44& matrix);
    // Address: 0x024EB444
    static void setMatrixCallback_(void* obj, const Mat44& matrix);

protected:
    struct LightParam
    {
        bool            enable;
        sead::Vector3f  dir;
        FFLColor        ambient;
        FFLColor        diffuse;
        FFLColor        specular;
    };
    static_assert(sizeof(LightParam) == 0x40);

    struct Material
    {
        FFLColor    ambient;
        FFLColor    diffuse;
        FFLColor    specular;
        f32         specular_power;
        s32         specular_mode;
    };
    static_assert(sizeof(Material) == 0x38);

    struct RimParam
    {
        union
        {
            FFLColor    color;
            struct  // IDEK man
            {
                s32 color_r;
                s32 color_g;
                s32 color_b;
                s32 color_a;
            };
        };
        f32         power;
    };
    static_assert(sizeof(RimParam) == 0x14);

    struct SpecularParam
    {
        FFLColor    hair_specular;
        f32         mask;
    };
    static_assert(sizeof(SpecularParam) == 0x14);

    const agl::ShaderProgramArchive*    mShaderArchive;
    const agl::ShaderProgram*           mShaderProgram;
    sead::Buffer<GX2AttribStream>       mAttribute;
    GX2FetchShader                      mFetchShader;
    FFLShaderCallback                   mCallback;
    GX2Sampler                          mSampler;
    Mii::Model*                         mModel;
    agl::TextureSampler                 mEnvSampler_Star;
    agl::TextureSampler                 mEnvSampler_P;
    LightParam                          mLightParam;
    Material                            mMaterial[FFL_MODULATE_TYPE_SHAPE_MAX];
    RimParam                            mRimParam;
    SpecularParam                       mSpecularParam;
};
static_assert(sizeof(ShaderProgram) == 0x5F0, "Mii::ShaderProgram size mismatch");

} // namespace Mii
