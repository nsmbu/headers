#pragma once

#include <graphics/Material.h>

#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>

#include <nw/g3d/g3d_MaterialObj.h>

/*
unsigned long MaterialG3D::convertTexSrtEx<0>(void*, void const*, nn::g3d::ResShaderParam const*, void const*)
unsigned long MaterialG3D::convertTexSrtEx<1>(void*, void const*, nn::g3d::ResShaderParam const*, void const*)
unsigned long MaterialG3D::convertTexSrtEx<2>(void*, void const*, nn::g3d::ResShaderParam const*, void const*)
unsigned long MaterialG3D::convertTexSrtEx<3>(void*, void const*, nn::g3d::ResShaderParam const*, void const*)
unsigned long MaterialG3D::convertTexSrtEx<4>(void*, void const*, nn::g3d::ResShaderParam const*, void const*)
unsigned long MaterialG3D::convertTexSrtEx<5>(void*, void const*, nn::g3d::ResShaderParam const*, void const*)
unsigned long MaterialG3D::convertTexSrtEx<6>(void*, void const*, nn::g3d::ResShaderParam const*, void const*)
unsigned long MaterialG3D::convertTexSrtEx<7>(void*, void const*, nn::g3d::ResShaderParam const*, void const*)

MaterialG3D::convertTexSrtExImp_(void*, void const*, nn::g3d::TexSrt const&)
*/

// vtbl Address: 0x100BBC1C
class MaterialG3D : public Material
{
public:
    MaterialG3D(nw::g3d::MaterialObj* material)
        : mMaterialObj(material)
    {
    }

    // Address: 0x024E6CA4
    void setTextureMatrixImpl_(s32 index, const sead::Vector2f& scale, const Angle& rotate, const sead::Vector2f& translate) override;
    // Address: 0x024E7064
    void setTextureSRTImpl_(s32 index, const sead::Vector2f& scale, const Angle& rotate, const sead::Vector2f& translate) override;
    // Address: 0x024E71F0
    void getTextureSRTImpl_(s32 index, sead::Vector2f* scale = nullptr, Angle* rotate = nullptr, sead::Vector2f* translate = nullptr) override;
    // Address: 0x024E737C
    void setTevColorImpl_(s32 index, const sead::Color4f& color) override;
    // Address: 0x024E74AC
    void getTevColorImpl_(s32 index, sead::Color4f* color) override;
    // Address: 0x024E7598
    void setTevKonstColorImpl_(s32 index, const sead::Color4f& color) override;
    // Address: 0x024E76C8
    void getTevKonstColorImpl_(s32 index, sead::Color4f* color) override;

    sead::Matrix34f& getTexSrtMtx(s32 index) { return mTexSrtMtx[index]; }
    const sead::Matrix34f& getTexSrtMtx(s32 index) const { return mTexSrtMtx[index]; }

    nw::g3d::MaterialObj* getMaterialObj() { return mMaterialObj; }

protected:
    nw::g3d::MaterialObj*               mMaterialObj;
    sead::SafeArray<sead::Matrix34f, 8> mTexSrtMtx;
};
static_assert(sizeof(MaterialG3D) == 0x188, "MaterialG3D size mismatch");
