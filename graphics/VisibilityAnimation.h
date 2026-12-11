#pragma once

#include <graphics/Animation.h>

#include <container/seadPtrArray.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>

#include <nw/g3d/g3d_VisibilityAnimObj.h>

class Model;
class ModelG3D;
class ModelRes;

// vtbl Address: 0x100BEAE4
class VisibilityAnimation : public Animation
{
public:
    // Address: 0x0250B4F8
    VisibilityAnimation();

    // Address: 0x0250B7B8
    bool initialize(Model* model, ModelRes* mdl_res, const sead::PtrArray<ModelRes>* anim_mdl_res_array, sead::Heap* heap);

    bool isValid() const { return mRes && mModel; }

    // Address: 0x0250B93C
    void bindModelSlot(ModelG3D* model, s32 index);
    // Address: 0x0250B8DC
    void unbindModelSlot();

protected:
    // Address: 0x0250B8F0
    void bindModelSlotImpl_(/* ModelG3d* model, s32 index */);

public:
    /**
     * @brief Plays a bone visibility animation.
     * @par Address: 0x0250B980
     */
    void setRes(const ModelRes* mdl_res, const sead::SafeString& name);

    void update() override;

    nw::g3d::VisibilityAnimObj& getAnimObj() { return mAnimObj; }
    const nw::g3d::VisibilityAnimObj& getAnimObj() const { return mAnimObj; }

    nw::g3d::res::ResVisibilityAnim* getResource() const { return mRes; }

    const ModelG3D* getModel() const { return mModel; }
    s32 getIndex() const { return mIndex; }

protected:
    static void updateInitArg_(nw::g3d::VisibilityAnimObj::InitArg* arg, const ModelRes* mdl_res);

protected:
    nw::g3d::VisibilityAnimObj          mAnimObj;
    nw::g3d::res::ResVisibilityAnim*    mRes;
    const ModelG3D*                     mModel;
    s32                                 mIndex;
    void*                               mBuffer;
};
static_assert(sizeof(VisibilityAnimation) == 0x84, "VisibilityAnimation size mismatch");
