#pragma once

#include <graphics/Animation.h>

#include <container/seadPtrArray.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>

#include <nw/g3d/g3d_TexPatternAnimObj.h>

class Model;
class ModelG3D;
class ModelRes;

// vtbl Address: 0x100BEA2C
class TexturePatternAnimation : public Animation
{
public:
    // Address: 0x0250AECC
    TexturePatternAnimation();

    // Address: 0x0250B058
    bool initialize(const Model* model, ModelRes* mdl_res, const sead::PtrArray<ModelRes>* anim_mdl_res_array, sead::Heap* heap);

    bool isValid() const { return mRes && mModel; }

    // Address: 0x0250B1A8
    void bindModelSlot(ModelG3D* model, s32 index);
    // Address: 0x0250B148
    void unbindModelSlot();

protected:
    // Address: 0x0250B15C
    void bindModelSlotImpl_(/* ModelG3D* model, s32 index */);

public:
    // Address: 0x0250B1EC
    void setRes(ModelRes* mdl_res, const sead::SafeString& name);

    // Address: 0x0250B38C
    bool changeTextureRes(const sead::SafeString& name, const nw::g3d::res::ResTexture* texture);

    // Address: 0x0250B3F0
    void update() override;

    nw::g3d::TexPatternAnimObj& getAnimObj() { return mAnimObj; }
    const nw::g3d::TexPatternAnimObj& getAnimObj() const { return mAnimObj; }

    nw::g3d::res::ResTexPatternAnim* getResource() const { return mRes; }

    const ModelG3D* getModel() const { return mModel; }
    s32 getIndex() const { return mIndex; }

protected:
    static void updateInitArg_(nw::g3d::TexPatternAnimObj::InitArg* arg, const ModelRes* mdl_res);

protected:
    nw::g3d::TexPatternAnimObj          mAnimObj;
    nw::g3d::res::ResTexPatternAnim*    mRes;
    const ModelG3D*                     mModel;
    s32                                 mIndex;
};
static_assert(sizeof(TexturePatternAnimation) == 0x84, "TexturePatternAnimation size mismatch");
