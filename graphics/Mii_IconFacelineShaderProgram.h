#pragma once

#include <common/aglShaderProgramArchive.h>
#include <common/aglTextureSampler.h>
#include <container/seadSafeArray.h>
#include <heap/seadHeap.h>
#include <math/seadMatrix.h>

namespace Mii {

class IconFacelineShaderProgram
{
public:
    enum Uniform
    {
        cUniform_WorldMtx = 0,
        cUniform_ViewMtx,
        cUniform_ProjMtx,
        cUniform_ResolutionX,
        cUniform_ResolutionY,
        cUniform_LineWidth,
        cUniform_Num
    };
    static_assert(cUniform_Num == 6);

    enum Sampler
    {
        cSampler_Depth = 0,
        cSampler_Color,
        cSampler_Num
    };
    static_assert(cSampler_Num == 2);

public:
    // Address: 0x024E9078
    IconFacelineShaderProgram();

    ~IconFacelineShaderProgram()
    {
        destroy();
    }

    // Address: 0x024E90EC
    static void setupShaderLocation(agl::ShaderProgramArchive* archive, sead::Heap* heap);

    // Address: 0x024E92C0
    bool prepare();
    // Address: 0x024E9704
    void destroy();

    void activate() const
    {
        mShaderProgram->activate();
    }

    // Address: 0x024E92C4
    void setupMatrix(/* agl::DrawContext*, */ const sead::Matrix34f& view_mtx, const sead::Matrix44f& proj_mtx, const sead::Matrix34f& world_mtx);
    // Address: 0x024E93CC
    void setupResolution(/* agl::DrawContext*, */ u32 width, u32 height);
    // Address: 0x024E94E8
    void setupLineWidth(/* agl::DrawContext* */ s32 line_width);

    /**
     * @param sampler See @c Mii::IconFacelineShaderProgram::Sampler
     * @par Address: 0x024E9580
     */
    bool bindTexture(/* agl::DrawContext* */ agl::TextureData* texture_data, u32 sampler);

protected:
    // Address: 0x024E9210
    bool load_();

protected:
    const agl::ShaderProgramArchive*        mShaderArchive;
    const agl::ShaderProgram*               mShaderProgram;
    sead::SafeArray<agl::TextureSampler, 2> mTextureSampler;
};
static_assert(sizeof(IconFacelineShaderProgram) == 0x348, "Mii::IconFacelineShaderProgram size mismatch");

} // namespace Mii
