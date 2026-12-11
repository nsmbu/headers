#pragma once

#include <graphics/Animation.h>

#include <container/seadPtrArray.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>

#include <nw/g3d/g3d_ShapeAnimObj.h>

class Model;
class ModelG3D;
class ModelRes;

// vtbl Address: 0x100BE4D4
class ShapeAnimation : public Animation
{
public:
    // Address: 0x024FFD4C
    ShapeAnimation();

    // Address: 0x024FFEDC
    bool initialize(Model* model, ModelRes* mdl_res, const sead::PtrArray<ModelRes>* anim_mdl_res_array, sead::Heap* heap);

    bool isValid() const { return mRes && mModel; }

    // Address: 0x02500030
    void bindModelSlot(ModelG3D* model, s32 index);
    // Address: 0x024FFFD0
    void unbindModelSlot();

protected:
    // Address: 0x024FFFE4
    void bindModelSlotImpl_(/* ModelG3D* model, s32 index */);

public:
    // Address: 0x02500074
    void setRes(ModelRes* mdl_res, const sead::SafeString& name);
    // Address: 0x025001FC
    void update() override;

    nw::g3d::ShapeAnimObj& getAnimObj() { return mAnimObj; }
    const nw::g3d::ShapeAnimObj& getAnimObj() const { return mAnimObj; }

    nw::g3d::res::ResShapeAnim* getResource() const { return mRes; }

    const ModelG3D* getModel() const { return mModel; }
    s32 getIndex() const { return mIndex; }

protected:
    // Address: 0x024FFDD0
    static void updateInitArg_(nw::g3d::ShapeAnimObj::InitArg* arg, const ModelRes* mdl_res);

protected:
    nw::g3d::ShapeAnimObj       mAnimObj;
    nw::g3d::res::ResShapeAnim* mRes;
    const ModelG3D*             mModel;
    s32                         mIndex;
    void*                       mBuffer;
};
static_assert(sizeof(ShapeAnimation) == 0x88, "ShapeAnimation size mismatch");
