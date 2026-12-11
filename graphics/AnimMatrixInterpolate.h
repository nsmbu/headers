#pragma once

#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <prim/seadBitFlag.h>

class Model;

/*
TODO: a lot of inlining going on here. come back to this

AnimMatrixInterpolate::remove()
AnimMatrixInterpolate::onInvalid(int)
AnimMatrixInterpolate::offInvalid(int)
AnimMatrixInterpolate::finishInterpolate_()
*/

class AnimMatrixInterpolate
{
    // NSMBW: m3d::mdl_c::mdlCallback_c

public:
    enum BoneFlag
    {
        cBoneFlag_BlendEnable = 0,
        cBoneFlag_BlendDisable
    };

public:
    // Address: 0x024D4FB8
    AnimMatrixInterpolate(s32 bone_num_max);
    // Address: 0x024D5210
    virtual ~AnimMatrixInterpolate();

    // Address: 0x024D5248
    void set(f32 duration);
    // Address: 0x024D5224
    void reset_();

    // Address: 0x024D5288
    void calc();

    // Address: 0x024D5354
    void updateInterpolate_(sead::Matrix34f* bone_rt, sead::Vector3f* bone_scale, s32 bone_index);
    // Address: 0x024D5710
    void setNodeLocalMatrix(Model* model);

    // Address: 0x024D56FC
    void offUpdate();

    // Address: 0x024D52FC
    bool isActive_() const;

    bool isEnd() const
    {
        return mBlendWeight == 0.0f;
    }

    // Address: 0x024D532C
    bool isInvalid(s32 bone_index) const;
    // Address: 0x024D57DC
    void setBlendDisable(s32 bone_index);

    f32 getRatioTrg() const
    {
        return mRatioTrg;
    }

protected:
    // NSMBW: nw4r::g3d::ChrAnmResult
    sead::Buffer<sead::Vector3f>    mBoneTrans;
    sead::Buffer<sead::Quatf>       mBoneRot;
    sead::Buffer<sead::Vector3f>    mBoneScale;

    // New in NSMBU: Per-bone blend disable
    sead::Buffer<BoneFlag>          mBoneFlag;

    s32                             mBoneNumMax;

    // NSMBW: m3d::calcRatio_c
    f32                             mBlendWeight;
    f32                             mCounter;
    f32                             mInvDuration;
    f32                             mRatioSrc;
    f32                             mRatioTrg;
    bool                            mIsFramesPrepared;
    bool                            mIsActive;
};
static_assert(sizeof(AnimMatrixInterpolate) == 0x40, "AnimMatrixInterpolate size mismatch");
