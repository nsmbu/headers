#pragma once

#include <player/PlayerModel.h>

// vtbl Address: 0x10173EBC
class MarioModel : public PlayerModel
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EBA7C
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EBA98
    SEAD_RTTI_OVERRIDE(MarioModel, PlayerModel)

public:
    enum BonusCapType
    {
        cBonusCap_Normal = 0,
        cBonusCap_Small,
        cBonusCap_Num
    };
    static_assert(cBonusCap_Num == 2);

    enum
    {
        cBonusCapTexAnm_Color = 0,
        cBonusCapTexAnm_Num
    };
    static_assert(cBonusCapTexAnm_Num == 1);

    enum HeadMaterial
    {
        cHeadMaterial_Eye = 0,
        cHeadMaterial_Face,
        cHeadMaterial_Hair,
        cHeadMaterial_Hat,
        cHeadMaterial_Num
    };
    static_assert(cHeadMaterial_Num == 4);

public:
    // Address: 0x0296CEB8
    MarioModel(PlayerModelType type, PlayerMode mode, Renderer::SceneType scene_type, bool override_lightmap);
    // Address: 0x0296EA9C
    ~MarioModel() override { }

    // Address: 0x0296D258
    void playAnimation() override;

    // Address: 0x0296D2AC
    void draw() override;

    // Address: 0x0296D310
    void setDrawPriority(DrawPriorityOpa prio_opa, DrawPriorityXlu prio_xlu) override;
    // Address: 0x0296D3CC
    void setDrawFlag(u32 flag) override;

    // Address: 0x0296D494
    void setHeadType(HeadType id) override;
    // Address: Deleted
    void updateBonusCap() override;

    // Address: 0x0296D4AC
    void setBodyColorType(BodyColorType color_type, bool keep_head_konst3) override;

    // Address: 0x0296D6EC
    void calcCore_() override;

    // Address: 0x0296D840
    void setBodyType_(BodyType id) override;

    // Address: 0x0296D880
    void setFaceExpressionImpl_(PlayerAnm::FaceExpression type) override;

    // Address: 0x0296D884
    bool setPersonalAnm_(/* f32*, */ ModelRes** anm_res, sead::BufferedSafeString* anm_name, PlayerAnmLabel::AnmType anm_id, bool body) override;

    // Address: 0x0296E140
    f32 getAimMotionShareScale_() override;
    // Address: 0x0296E1D8
    f32 getStoopOffset_() override;

    f32 getHeadTevColor0Alpha(s32 idx_material) const override
    {
        return mHeadTevColor0Alpha[idx_material];
    }

    void setHeadTevColor0Alpha(s32 idx_material, f32 value) override
    {
        mHeadTevColor0Alpha[idx_material] = value;
    }

    // Address: 0x0296E24C
    void playInfinityFlyingColorAnm() override;

protected:
    ModelRes*                                   mLuigiAnmRes;
    sead::SafeArray<AnimModel*, cBonusCap_Num>  mBonusCap;
    HeadType                                    mHeadID;
    BonusCapType                                mBonusCapType;
    bool                                        mIsBonusCap;
    sead::SafeArray<f32, cHeadMaterial_Num>     mHeadTevColor0Alpha;
};
static_assert(sizeof(MarioModel) == 0x240, "MarioModel size mismatch");
