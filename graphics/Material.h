#pragma once

#include <gfx/seadColor.h>
#include <math/seadVector.h>

class Angle;

class Material
{
public:
    virtual void setTextureMatrixImpl_(s32 index, const sead::Vector2f& scale, const Angle& rotate, const sead::Vector2f& translate) = 0;
    virtual void setTextureSRTImpl_(s32 index, const sead::Vector2f& scale, const Angle& rotate, const sead::Vector2f& translate) = 0;
    virtual void getTextureSRTImpl_(s32 index, sead::Vector2f* scale = nullptr, Angle* rotate = nullptr, sead::Vector2f* translate = nullptr) = 0;
    virtual void setTevColorImpl_(s32 index, const sead::Color4f& color) = 0;
    virtual void getTevColorImpl_(s32 index, sead::Color4f* color) = 0;
    virtual void setTevKonstColorImpl_(s32 index, const sead::Color4f& color) = 0;
    virtual void getTevKonstColorImpl_(s32 index, sead::Color4f* color) = 0;
};
static_assert(sizeof(Material) == 0x4, "Material size mismatch");
