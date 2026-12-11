#pragma once

#include <graphics/AnimMatrixInterpolate.h>
#include <player/PlayerEnum.h>
#include <player/PlayerModelBase.h>
#include <game/PlayerInfo.h>

// TODO: not confident about this file

enum BodyColorType
{
    cColorType_Invalid = 0,
    cColorType_Normal,
    cColorType_Fire,
    cColorType_Ice
};
static_assert(sizeof(BodyColorType) == 0x4, "BodyColorType size mismatch");

/*
PlayerModel::saveHeadTevColor1Alpha_()
PlayerModel::setBoneIndex_()
PlayerModel::getJointMtx(sead::Matrix34<float>*, sead::SafeStringBase<char> const&) const
PlayerModel::getGoBlackColorReg_(sead::Color4f*) const
PlayerModel::getGoWhiteColorReg_(sead::Color4f*) const
PlayerModel::setDoorDarkBlack_(float)
PlayerModel::setDoorDarkWhite_(float)

PlayerModel::calcFinalImpl_()

PlayerModel::setInfinityFlyingColorAnm_(Model*)

PlayerModel::updateInfinityFlyingColorAnm()
PlayerModel::setFaceExpressionLastFrame()
PlayerModel::setPersonalAnm_(float*, ModelRes**, sead::BufferedSafeStringBase<char>*, PlayerAnmLabel::AnmType, bool)
PlayerModel::setLowWalkAnm_(float*, sead::BufferedSafeStringBase<char>*, PlayerAnmLabel::AnmType, bool)
PlayerModel::setPersonalRideAnm_(ModelRes**, sead::BufferedSafeStringBase<char>*, PlayerAnmLabel::AnmType)
PlayerModel::setAnm(PlayerAnmLabel::AnmType, float, float, float)
PlayerModel::setTailAnm_(ModelRes*, sead::SafeStringBase<char> const&, FrameControl::PlayMode, float, float)
PlayerModel::setFootAnm_(ModelRes*, sead::BufferedSafeStringBase<char>&, FrameControl::PlayMode, float, float, float)
PlayerModel::setBodyAnm_(ModelRes*, sead::BufferedSafeStringBase<char>&, FrameControl::PlayMode, float, float, float)
PlayerModel::releaseBodyAnm(float)
PlayerModel::setAnmWheanReleaseBodyAnm_(float)
PlayerModel::setCarryBodyAnm_(bool, float)
PlayerModel::setAnmBindBone_()
PlayerModel::getPropelBoneIndex() const
PlayerModel::calcFaceAnimInteporate_()
PlayerModel::beforeUpdateWorldMatrix_()
PlayerModel::PlayerArcData::~PlayerArcData()
*/

// vtbl Address: 0x1016BA2C
class PlayerModel : public PlayerModelBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101E9D28
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EBA74
    SEAD_RTTI_OVERRIDE(PlayerModel, PlayerModelBase)

public:
    enum BodyType
    {
        cBodyType_Normal = 0,
        cBodyType_Small,
        cBodyType_Propeller,
        cBodyType_Penguin,
        cBodyType_Squirrel,
        cBodyType_Num
    };
    static_assert(cBodyType_Num == 5);
    static_assert(sizeof(BodyType) == 0x4, "PlayerModel::BodyType size mismatch");

    enum JointNo
    {
        cJointNo_AllRoot = 0,
        cJointNo_SklRoot,
        cJointNo_LegL1,
        cJointNo_LegL2,
        cJointNo_AnkleL1,
        cJointNo_LegR1,
        cJointNo_LegR2,
        cJointNo_AnkleR1,
        cJointNo_Spin,
        cJointNo_ArmL1,
        cJointNo_ArmL2,
        cJointNo_WristL1,
        cJointNo_ArmR1,
        cJointNo_ArmR2,
        cJointNo_WristR1,
        cJointNo_CapPosition,
        cJointNo_Face1,
        cJointNo_WingLegL,
        cJointNo_WingLegR,
        cJointNo_WingArmL,
        cJointNo_WingArmR,
        cJointNo_Wing,
        cJointNo_WingTail1,
        cJointNo_WingTail2,
        cJointNo_Num,

        cJointNo_NumWing = cJointNo_WingTail2 - cJointNo_WingLegL + 1
    };
    static_assert(cJointNo_Num == 24);
    static_assert(cJointNo_NumWing == 7);

    enum EnvType
    {
        cEnvType_Normal = 0,
        cEnvType_Star,
        cEnvType_P,
        cEnvType_Num
    };
    static_assert(cEnvType_Num == 3);

    enum EnvTypeFlag
    {
        cEnvTypeFlag_Star   = 1 << cEnvType_Star,
        cEnvTypeFlag_P      = 1 << cEnvType_P
    };

    struct TexAnmData
    {
        sead::SafeString    name;
        FrameControl::PlayMode play_mode;
        f32                 rate;
        f32                 frame;      // No longer used
    };
    static_assert(sizeof(TexAnmData) == 0x14);

    enum
    {
        cTexAnm_Color = 0,
        cTexAnm_Head,
        cTexAnm_Num
    };
    static_assert(cTexAnm_Num == 2);

    enum
    {
        cShuAnm_Color_Star = 0,
        cShuAnm_1,
        cShuAnm_Color_PtoNml,
        cShuAnm_Num
    };
    static_assert(cShuAnm_Num == 3);

    struct PlayerArcData;

public:
    // Address: 0x0291A230
    PlayerModel(const PlayerArcData& res_hio, PlayerModelType type, PlayerMode mode, Renderer::SceneType scene_type, bool override_lightmap);
    // Address: 0x02920B2C
    ~PlayerModel() override { }

    // Address: 0x0291A3D8
    void draw() override;

    // Address: 0x0291A420
    f32 getModelScale() override;

    // Address: 0x0291A444
    void setDrawPriority(DrawPriorityOpa prio_opa, DrawPriorityXlu prio_xlu) override;
    // Address: 0x0291A530
    void setDrawFlag(u32 flag) override;

    // Address: 0x0291A720
    void setDoorDark(DarkType type, f32 value) override;
    // Address: 0x0291A664
    void setDoorDarkImpl_(DarkType type, f32 value);

    // Address: 0x0291A744
    void startStarAnm() override;
    // Address: 0x0291A768
    void endStarAnm() override;
    
    // Address: 0x0291BF94
    void setFaceExpression_(PlayerAnm::FaceExpression type) override;

    // Address: 0x02920A18
    void calcFinalImpl_() override;

    // Address: 0x0291C4D8
    bool setPersonalAnm_(ModelRes** anm_res, sead::BufferedSafeString* anm_name, PlayerAnmLabel::AnmType anm_id, bool body) override;
    // Address: 0x0291DDE4
    bool setPersonalRideAnm_(ModelRes** anm_res, sead::BufferedSafeString* anm_name, PlayerAnmLabel::AnmType anm_id) override;

    // Address: 0x0291E8C0
    void setAnm(PlayerAnmLabel::AnmType anm_id, f32 rate, f32 blend_duration = 0.0f, f32 frame = 0.0f) override;
    // Address: 0x0291E9A8
    void setFootAnm_(ModelRes* anm_res, const sead::BufferedSafeString& anm_name, FrameControl::PlayMode mode, f32 rate, f32 frame, f32 blend_duration) override;
    // Address: 0x0291EB30
    void setBodyAnm_(ModelRes* anm_res, const sead::BufferedSafeString& anm_name, FrameControl::PlayMode mode, f32 rate, f32 frame, f32 blend_duration) override;
    // Address: 0x0291ED04
    void releaseBodyAnm(f32 blend_duration) override;
    // Address: 0x0291EF78
    void setCarryBodyAnm(bool bubble_reset_frame, f32 blend_duration) override;

    // Address: 0x0291F180
    void setAnmBindBone_() override;

    // Address: 0x02920118
    void getJointMtx(sead::Matrix34f* mtx, const sead::SafeString& name) const override;

    virtual void setBodyColorType(BodyColorType color_type, bool keep_head_konst3) = 0;

    virtual void setMiiBodyColor(PlayerInfo::PlayerColor mii_color)
    {
    }

    virtual void setHeadType(HeadType id)
    {
    }

    virtual void updateBonusCap()
    {
    }

    virtual void playInfinityFlyingColorAnm()
    {
    }

    virtual void setPlayerNo(s32 player_no)
    {
        mPlayerNo = player_no;
    }

    virtual void setWearCapMii(bool wear)
    {
    }

    virtual bool isWearCapMii()
    {
        return false;
    }
    
    // Address: 0x0291BEEC
    virtual void setBodyType_(BodyType id);

    virtual void setFaceExpressionImpl_(PlayerAnm::FaceExpression type) = 0;

    virtual f32 getAimMotionShareScale_() = 0;
    virtual f32 getStoopOffset_() = 0;

    // Address: 0x0291F6B8
    virtual void changeTextureSetPlayerMode_();

    // Address: 0x0291F8F8
    virtual void setStarColorAnm_();
    // Address: 0x0291FB58
    virtual void removeStarColorAnm_();
    // Address: 0x0291FB64
    virtual void removeOldStarColorAnm_();

    virtual f32 getHeadTevColor0Alpha(s32 idx_material) const = 0;
    virtual void setHeadTevColor0Alpha(s32 idx_material, f32 value) = 0;

    // Address: 0x0291FB9C
    virtual void setInvTevColor0(f32 value);
    // Address: 0x0291FD90
    virtual void setTevKColor3(f32 value);

    // Address: 0x0291FF7C
    virtual void setJointMap();

    // Address: 0x0291A78C
    void getHeadNodeMatrix(sead::Matrix34f* mtx) const;

    PlayerMode getPlayerMode() const
    {
        return mPlayerMode;
    }

    // Address: 0x0291A980
    void setPlayerModeImpl_(PlayerMode mode);

    // Address: 0x0291AC9C
    void setPlayerMode(PlayerMode mode);

    // Address: 0x0291ADF0
    bool getHeadPropelJointMtx(sead::Matrix34f* mtx) const;

    // Address: 0x0291AE58
    bool checkChange_MusaPtoNml(); //! idk
    // Address: 0x0291AFAC
    void postChange_MusaPtoNml(); //! idk

    // Address: 0x0291AFF4
    bool isActiveLookCamera();
    // Address: 0x0291B004
    void onRequestFastLookCamera();

    // Address: 0x0291B010
    void createPlayerModel_(sead::PtrArray<ModelRes>* anim_mdl_res_array);

    // Address: 0x0291B348
    void playBodyAnimation_();
    // Address: 0x0291B448
    void playHeadAnimation_();

    // Address: 0x0291BD40
    void calcBodyModel_();
    // Address: 0x0291BDF0
    void calcFaceModel_();

    // Address: 0x0291A1CC
    void setFlagEnableBodyType_();

    // Address: 0x0291B384
    void updateWinkTexAnm_();

    // Address: 0x0291B494
    void updateLookCameraNeckAngle_();

    // Address: 0x0291AB0C
    void calcBlendRate_();

    // Address: 0x0291B73C
    void resetMusasabiBoneMatrix_();

    // Address: 0x0291B8F8
    void updateNeckMtx_();

    // Address: 0x0291BA00
    void updateMotionShareScale_();

    // Address: 0x0291BC70
    void setEyePos_();

    // Address: 0x0291AA1C
    void copyAnm_();

    // Address: 0x0291AB50
    void resetFaceExpression_();

    // Address: 0x0291BF10
    void setHeadTexAnm(PlayerAnm::FaceExpression type); //! idk

    // Address: 0x0291BEFC
    const TexAnmData& getTexAnmInfo_(PlayerAnm::FaceExpression type) const;
    
    // Address: 0x0291BFF4
    bool getLowWalkAnmName(sead::BufferedSafeString* anm_name, PlayerAnmLabel::AnmType anm_id, bool body);

    // Address: 0x0291E8EC
    void setTailAnm(const ModelRes* anm_res, const sead::SafeString& anm_name, FrameControl::PlayMode mode, f32 rate, f32 frame);

    // Address: 0x0291EC24
    bool releaseMusaGlideCarryAnm(f32 blend_duration);

    // Address: 0x0291F430
    void changeLightTexture_(AnimModel* anim_model);

    // Address: 0x0291F408
    EnvType getLightMapType_() const;

    // Address: 0x0291F734
    void setStarAnm_(AnimModel* anim_model, ModelRes* mdl_res, const sead::SafeString& name, f32 frame); //! name might not be ref
    // Address: 0x0291F7B0
    void removeStarAnm_(AnimModel* anim_model);

    // Address: 0x0291FAB0
    void removeStarColorAnmImpl_(AnimModel* head_anim_model, AnimModel* body_anim_model);

    // Address: 0x0291F9C0
    void resetTevKColor3Alpha(Model* model);

    // Address: 0x0291AB74
    void resetTevColor0Alpha();

    // Address: 0x02920024
    JointNo getJointNo_(const sead::SafeString& name) const;

    void getJointMtx(sead::Matrix34f* mtx, JointNo id) const
    {
        PlayerModelBase::getJointMtxByIndex(mtx, mJointMap[id]);
    }

    void getJointPos(sead::Vector3f* pos, JointNo id) const
    {
        PlayerModelBase::getJointPosByIndex(pos, mJointMap[id]);
    }

    void getJointPos(sead::Vector3f* pos, const sead::SafeString& name) const
    {
        PlayerModelBase::getJointPos(pos, name);
    }

    void setPropelRollAngle(const Angle& angle)
    {
        mPropelRollAngle = angle;
    }

    void setPropelRollSpeed(const Angle& speed)
    {
        mPropelRollSpeed = speed;
    }

    void setPropelScale(f32 scale)
    {
        mPropelScale = scale;
    }

    AnimModel* getBodyModel(BodyType type) const
    {
        return mModelArray[type];
    }

    AnimModel* getHeadModel(BodyType type) const
    {
        return mModelArray[type];
    }

    BodyType getBodyID()
    {
        return mNowBodyID;
    }

    s32 getPlayerNo() const
    {
        return mPlayerNo;
    }

protected:
    inline void setHeadTexAnm_(AnimModel& head_anim_model, const TexAnmData& tex_anm_data);

protected:
    sead::SafeArray<AnimModel*, cBodyType_Num>  mModelArray;
    sead::SafeArray<AnimModel*, cBodyType_Num>  mHeadModelArray;
    const PlayerArcData&                        mResHio;
    AnimModel*                                  mHeadModel;
    BodyType                                    mOldBodyID;
    BodyType                                    mNowBodyID;
    sead::BitFlag16                             mModelLoadFlag;
    sead::SafeArray<s32, cJointNo_Num>          mJointMap;
    s32                                         mPlayerNo;
    AnimMatrixInterpolate                       mCalcRatio;
    PlayerMode                                  mPlayerMode;
    PlayerMode                                  mPlayerModeOverride;
    BodyColorType                               mColorType;
    Angle                                       mFaceAngle;
    Angle                                       mFaceAngleTarget;
    s32                                         mFaceRotTimer;
    s32                                         mFaceRotFrameCnt;
    bool                                        mClampFaceRotTimer;
    Angle                                       mPropelRollAngle;
    Angle                                       mPropelRollSpeed;
    f32                                         mPropelScale;
    f32                                         mAimMotionScale;        // lerp of mAimMotionScaleBase and mAimMotionScaleTarget
    f32                                         mAimMotionScaleTarget;
    f32                                         mAimMotionScaleBase;
    DarkType                                    mDarkType;
    f32                                         mDarkColorValue;
    sead::BitFlag32                             mEnvTypeFlag;
    bool                                        mOverrideLightMap;

    // Address: 0x1022AA9C
    static const Angle cPropelRollBaseSpeed;

    // Address: 0x101E699C
    static const TexAnmData cTexAnmData[];
};
static_assert(sizeof(PlayerModel) == 0x218, "PlayerModel size mismatch");
