#pragma once

#include <game/PlayerInfo.h>
#include <player/PlayerModel.h>

#include <common/aglTextureData.h>

namespace Mii {

class Model;

} // namespace Mii

/*
MiiModel::createMiiModel_(sead::Heap*)
MiiModel::createCapModel_(sead::PtrArray<ModelRes>*)
MiiModel::getTextureData_(agl::TextureData*, AnimModelEx<3, 2, 4, 0, 0>*, MiiModel::BodyTextureNo)
MiiModel::updateMiiModel_(sead::Matrix34<float> const&)
MiiModel::isCapModelDraw_() const
MiiModel::drawMiiModel_()
MiiModel::changeMiiFaceLightTexture_()
MiiModel::setDoorDarkBlack_(float)
MiiModel::setDoorDarkWhite_(float)

MiiModel::updateFaceExpressionAnime_()
MiiModel::updateCapModel_(sead::Matrix34<float> const&)

MiiModel::drawCapModel_()
MiiModel::changeTextureSetPlayerMode_()

MiiModel::removeStarColorAnmImpl_(AnimModelBase*, AnimModelBase*)

MiiModel::setCapModelTexturePatternAnm_(float, bool)
*/

// vtbl Address: 0x10174D6C
class MiiModel : public PlayerModel
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9E84
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EBA70
    SEAD_RTTI_OVERRIDE(MiiModel, PlayerModel)

public:
    static const s32 cMaterialMaxNum = 7;

    enum ModeHeadType
    {
        cModeHeadType_Normal = 0,
        cModeHeadType_Propeller,
        cModeHeadType_Penguin,
        cModeHeadType_Squirrel,
        cModeHeadType_Num
    };
    static_assert(cModeHeadType_Num == 4);

public:
    // Address: 0x029735D8
    MiiModel(PlayerModelType type, PlayerMode mode, Renderer::SceneType scene_type, PlayerInfo::PlayerColor color, PlayerInfo::MiiSelectID select_id, /* u32, */ sead::Heap* ffl_tmp_heap, bool override_lightmap /*, bool */);
    // Address: 0x0297548C
    ~MiiModel() override { }

    // Address: 0x02973800
    void playAnimation() override;

    // Address: 0x029738CC
    void draw() override;

    // Address: 0x02973908
    void setDrawPriority(DrawPriorityOpa prio_opa, DrawPriorityXlu prio_xlu) override;
    // Address: 0x029739B0
    void setDrawFlag(u32 flag) override;

    // Address: 0x02973BA0
    void setBodyColorType(BodyColorType color_type, bool keep_head_konst3) override;

    // Address: 0x02973EB4
    void setMiiBodyColor(PlayerInfo::PlayerColor mii_color) override;

    void setWearCapMii(bool wear) override
    {
        mWearCapMii = wear;
    }

    bool isWearCapMii() override
    {
        return mWearCapMii;
    }

    // Address: 0x02974354
    void calcCore_() override;

    // Address: 0x0297444C
    void setBodyType_(BodyType id) override;
    
    // Address: 0x029744EC
    void setFaceExpressionImpl_(PlayerAnm::FaceExpression type) override;

    // Address: 0x0297453C
    bool setPersonalAnm_(/* f32*, */ ModelRes** anm_res, sead::BufferedSafeString* anm_name, PlayerAnmLabel::AnmType anm_id, bool body) override;
    // Address: 0x029748B4
    bool setPersonalRideAnm_(/* f32*, */ ModelRes** anm_res, sead::BufferedSafeString* anm_name, PlayerAnmLabel::AnmType anm_id) override;

    // Address: 0x029749F0
    f32 getAimMotionShareScale_() override;

    // Address: 0x02974ADC
    void playInfinityFlyingColorAnm() override;

    // Address: 0x02974B68
    void setStarColorAnm_() override;
    // Address: 0x02974CD0
    void removeStarColorAnm_() override;
    // Address: 0x02974CDC
    void removeOldStarColorAnm_() override;

    // Address: 0x02974D18
    f32 getStoopOffset_() override;

    f32 getHeadTevColor0Alpha(s32 idx_material) const override
    {
        return mHeadTevColor0Alpha[idx_material];
    }

    void setHeadTevColor0Alpha(s32 idx_material, f32 value) override
    {
        mHeadTevColor0Alpha[idx_material] = value;
    }

    // Address: 0x02974D7C
    void setInvTevColor0(f32 value) override;
    // Address: 0x02974E68
    void setTevKColor3(f32 value) override;

protected:
    ModelRes*                               mMiiAnmRes;
    PlayerInfo::PlayerColor                 mColor;
    PlayerInfo::MiiSelectID                 mSelectID;
    Mii::Model*                             mFaceModel;
    agl::TextureData                        mEnvTexture_Star;
    agl::TextureData                        mEnvTexture_P;
    f32                                     mHeadPatAnmFrame;
    f32                                     mHeadPatAnmRate;
    FrameControl::PlayMode                  mHeadPatAnmPlayMode;
    sead::SafeArray<f32, cMaterialMaxNum>   mHeadTevColor0Alpha;
    ModeHeadType                            mNowModeHeadType;
    ModeHeadType                            mOldModeHeadType;
    sead::SafeArray<
        AnimModel*,
        cModeHeadType_Num
    >                                       mModeHeadModelArray;
    AnimModel*                              mModeHeadModel;
    sead::BitFlag16                         mModeHeadTypeLoadFlag;
    bool                                    mWearCapMii;
};
static_assert(sizeof(MiiModel) == 0x3A8, "MiiModel size mismatch");
