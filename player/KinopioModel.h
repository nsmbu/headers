#pragma once

#include <player/PlayerModel.h>

/*
KinopioModel::setKinopioNpcColorAnm_(AnimModelBase*, sead::SafeStringBase<char>)
*/

// vtbl Address: 0x10174520
class KinopioModel : public PlayerModel
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EBA80
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EBA9C
    SEAD_RTTI_OVERRIDE(KinopioModel, PlayerModel)

public:
    static const s32 cMaterialMaxNum = 4;

public:
    // Address: 0x0296EBDC
    KinopioModel(PlayerModelType type, PlayerMode mode, Renderer::SceneType scene_type, bool override_lightmap);

    // Address: 0x0296ED84
    void draw() override;

    // Address: 0x0296ED88
    void setBodyColorType(BodyColorType color_type, bool keep_head_konst3) override;

    // Address: 0x0296F138
    void playAnimation() override;

    // Address: 0x0296F16C
    void calcCore_() override;

    // Address: 0x0296F1A0
    void setFaceExpressionImpl_(PlayerAnm::FaceExpression type) override;

    // Address: 0x0296FAD4
    bool setPersonalAnm_(ModelRes** anm_res, sead::BufferedSafeString* anm_name, PlayerAnmLabel::AnmType anm_id, bool body) override;
    // Address: 0x02971078
    bool setPersonalRideAnm_(ModelRes** anm_res, sead::BufferedSafeString* anm_name, PlayerAnmLabel::AnmType anm_id) override;

    // Address: 0x029711B4
    f32 getAimMotionShareScale_() override;

    f32 getStoopOffset_() override
    {
        return 0.0f;
    }

    // Address: 0x02971234
    f32 getHeadTevColor0Alpha(s32 idx_material) const override;
    // Address: 0x02971250
    void setHeadTevColor0Alpha(s32 idx_material, f32 value) override;

    // Address: 0x0297126C
    void playInfinityFlyingColorAnm() override;

protected:
    ModelRes*                               mKinopioAnmRes;
    sead::SafeArray<f32, cMaterialMaxNum>   mTevColor0Alpha;
};
static_assert(sizeof(KinopioModel) == 0x22C, "KinopioModel size mismatch");
