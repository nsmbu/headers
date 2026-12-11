#pragma once

#include <graphics/Animation.h>

#include <container/seadPtrArray.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>

#include <nw/g3d/g3d_SkeletalAnimObj.h>

class Model;
class ModelG3D;
class ModelRes;

// vtbl Address: 0x100BDF44
class SkeletalAnimation : public Animation
{
public:
    // Address: 0x024FD7E8
    SkeletalAnimation();

    // Address: 0x024FD948
    bool initialize(Model* model, ModelRes* mdl_res, const sead::PtrArray<ModelRes>* anim_mdl_res_array, sead::Heap* heap);

    bool isValid() const { return mRes && mModel; }

    // Address: 0x024FDA98
    void bindModelSlot(ModelG3D* model, s32 index);
    // Address: 0x024FDA64
    void unbindModelSlot();

protected:
    // Address: 0x024FDA78
    void bindModelSlotImpl_(/* ModelG3D* model, s32 index */);

public:
    // Address: 0x024FDADC
    void setRes(ModelRes* mdl_res, const sead::SafeString& name);

    // Address: 0x024FDC64
    void unbindAnim(s32 idx_target);

    // Address: 0x024FDCB4
    void disableAnimAll();
    // Address: 0x024FDCF8
    void enableAnimR(s32 idx_bone);

    // Address: 0x024FDD1C
    void update() override;

    nw::g3d::SkeletalAnimObj& getAnimObj() { return mAnimObj; }
    const nw::g3d::SkeletalAnimObj& getAnimObj() const { return mAnimObj; }

    nw::g3d::res::ResSkeletalAnim* getResource() const { return mRes; }

    const ModelG3D* getModel() const { return mModel; }
    s32 getIndex() const { return mIndex; }

protected:
    // Address: 0x024FD86C
    static void updateInitArg_(nw::g3d::SkeletalAnimObj::InitArg* arg, const ModelRes* mdl_res);

protected:
    nw::g3d::SkeletalAnimObj        mAnimObj;
    void*                           mBuffer;
    const ModelG3D*                 mModel;
    s32                             mIndex;
    nw::g3d::res::ResSkeletalAnim*  mRes;
};
static_assert(sizeof(SkeletalAnimation) == 0x98, "SkeletalAnimation size mismatch");
