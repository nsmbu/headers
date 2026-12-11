#pragma once

#include <graphics/RenderObj.h>

#include <container/seadSafeArray.h>
#include <framework/seadCalculateTask.h>
#include <framework/seadTaskMgr.h>
#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <layer/aglDrawMethod.h>
#include <lighting/aglLightMapMgr.h>

#include <nw/g3d/res/g3d_ResTexture.h>

class ModelG3D;
class Model;

/*
LightMapMgr::setInstance_(sead::TaskBase*) //! TODO: needs srcsymrip update
LightMapMgr::prepareImpl_()
LightMapMgr::calcEffectColor(sead::Color4f*, unsigned int) const
LightMapMgr::enterKokoopaShip()
LightMapMgr::drawReflection_(agl::lyr::RenderInfo const&)
LightMapMgr::draw_(agl::lyr::RenderInfo const&)
LightMapMgr::getGroupName(int)
LightMapMgr::genMessage(sead::hostio::Context*)
LightMapMgr::listenPropertyEvent(sead::hostio::PropertyEvent const*)
LightMapMgr::LightMapObj::updateGPUBufferGlobal()
*/

// vtbl Address: 0x100BBA94
class LightMapMgr : public sead::CalculateTask
{
    // setInstance_()                               Address: 0x024E3A78
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D2C60
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024E3990
    SEAD_TASK_SINGLETON_DISPOSER(LightMapMgr)

public:
    static const s32 cLightMapNum = 2;

    enum ActorType
    {
        cActorType_Enemy = 0,
        cActorType_Boss,
        cActorType_MapObj,
        cActorType_Item,
        cActorType_Player,
        cActorType_DistantView,
        cActorType_Effect,

        cActorType_Num
    };
    static_assert(cActorType_Num == 7);

    enum EnvTypeCourseSelect
    {
        cEnvTypeCourseSelect_W1a = 0,
        cEnvTypeCourseSelect_W2a,
        cEnvTypeCourseSelect_W2b,
        cEnvTypeCourseSelect_W3a,
        cEnvTypeCourseSelect_W4a,
        cEnvTypeCourseSelect_W5a,
        cEnvTypeCourseSelect_W5b,
        cEnvTypeCourseSelect_W6a,
        cEnvTypeCourseSelect_W6b,
        cEnvTypeCourseSelect_W7a,
        cEnvTypeCourseSelect_W8a,
        cEnvTypeCourseSelect_W8b,
        cEnvTypeCourseSelect_W9a,
        cEnvTypeCourseSelect_Num
    };
    static_assert(cEnvTypeCourseSelect_Num == 13);

    static const s32 cLightMapNumAll = (cActorType_Num + cEnvTypeCourseSelect_Num) * cLightMapNum;

    static const s32 cLightMapHemisphereLightNum = 2;
    static const s32 cHemisphereLightNum = cLightMapHemisphereLightNum;

    static const s32 cLightMapDirectionalLightNumMain = 2;
    static const s32 cLightMapDirectionalLightNumCourse = 4;
    static const s32 cLightMapDirectionalLightNumCourseSelect = 2;
    static const s32 cLightMapDirectionalLightNum = sead::Mathi::max3(cLightMapDirectionalLightNumMain, cLightMapDirectionalLightNumCourse, cLightMapDirectionalLightNumCourseSelect);

    static const s32 cDirectionalLightNumMain = cLightMapDirectionalLightNumMain;
    static const s32 cDirectionalLightNumCourse = cActorType_Num * cLightMapDirectionalLightNumCourse;
    static const s32 cDirectionalLightNumCourseSelect = cEnvTypeCourseSelect_Num * cLightMapDirectionalLightNumCourseSelect;
    static const s32 cDirectionalLightNumAll = cDirectionalLightNumMain + cDirectionalLightNumCourse + cDirectionalLightNumCourseSelect;

    enum AmbColorType
    {
        cAmbColorType_EffectColor13_0 = 0,
        cAmbColorType_EffectColor13_1,
        cAmbColorType_EffectColor14_0,
        cAmbColorType_EffectColor14_1,
        cAmbColorType_EffectColor15_0,
        cAmbColorType_EffectColor15_1,
        cAmbColorType_WaterHalfFrontColor0,
        cAmbColorType_WaterHalfFrontKonst0,
        cAmbColorType_WaterHalfFrontKonst1,
        cAmbColorType_WaterHalfBehindColor0,
        cAmbColorType_WaterHalfBehindColor1,
        cAmbColorType_Num
    };
    static_assert(cAmbColorType_Num == 11);

    enum RenderStep
    {
        cRenderStep_CalcView = 0,
        cRenderStep_UpdateGPUBuffer,
        cRenderStep_LightDraw,
        cRenderStep_Num
    };
    static_assert(cRenderStep_Num == 3);

protected:
    class LightMapObj : public RenderObjBase
    {
    public:
        void updateGPUBufferGlobal() override;

    protected:
        agl::lght::LightMapMgr* mLightMapMgr;

        friend class LightMapMgr;
    };
    static_assert(sizeof(LightMapObj) == 0x8, "LightMapMgr::LightMapObj size mismatch");

    enum View
    {
        cView_Main = 0,
        cView_MainDRC,
        cView_Reflection,
        cView_ReflectionDRC,
        cView_Num
    };
    static_assert(cView_Num == 4);

public:
    // Address: 0x024E3A98
    LightMapMgr(const sead::TaskConstructArg& arg);
    // Address: 0x024E39BC
    ~LightMapMgr() override;

    agl::lght::LightMapMgr& getLightMapMgr() { return mLightMapMgr; }
    const agl::lght::LightMapMgr& getLightMapMgr() const { return mLightMapMgr; }

    bool overrideModelLightMap() const { return mOverrideModelLightMap; }
    void setOverrideModelLightMap(bool enable) { mOverrideModelLightMap = enable; }

    // Address: 0x024E4398
    void prepare() override;
    // Address: 0x024E4E30
    void enter() override;
    // Address: 0x024E5008
    void calc() override;

    // Address: 0x024E3DC0
    void applyEnvSettingImpl_(const u8* data, s32 = -1);
    // Address: 0x024E3EC0
    void loadAndApplyEnvSettingImpl_(const sead::SafeString& name, s32 = -1, sead::Heap* heap = nullptr);
    // Address: 0x024E3F14
    void loadAndApplyEnvSetting(const sead::SafeString& name, sead::Heap* heap = nullptr);

    // Address: 0x024E3FB0
    void enterCourseSelect(
        const sead::Camera* camera, const sead::Projection* projection,
        const sead::Camera* camera_drc = nullptr, const sead::Projection* projection_drc = nullptr
    );
    // Address: 0x024E3FFC
    void exitCourseSelect();

    // Address: 0x024E4094
    void applyLightMapSetting(const u8* data);
    // Address: 0x024E42D8
    void loadAndApplyLightMapSetting(const sead::SafeString& name, sead::Heap* heap = nullptr);

    // Address: 0x024E4318
    void loadAndApplyDefaultSetting(sead::Heap* heap = nullptr);

    // Address: 0x024E5040
    void assign(ModelG3D* model, bool set_mdl_dl_dirty);

    // Address: 0x024E51C0
    void loadAndApplyGroupEnvSetting(const sead::SafeString& name, const sead::SafeString& type, sead::Heap* heap = nullptr);

    // Address: 0x024E51C8
    void loadAndApplyCourseSelectSetting(sead::Heap* heap = nullptr);
    // Address: 0x024E53B4
    void applyW8DemoWeight(f32 weight);

    // Address: 0x024E54E4
    const agl::TextureSampler& getDiffuseTextureSampler(ActorType type) const;
    // Address: 0x024E5534
    const agl::TextureSampler& getSpecularTextureSampler(ActorType type) const;

    /**
     * @param type See @c LightMapMgr::AmbColorType
     * @par Address: 0x024E5584
     */
    void getAmbColor(sead::Color4f* color, u32 type) const;

    // Address: 0x024E5900
    void assignForCourseSelectObj(Model* model, u8 world_no, u8 sub_world_no) const;
    // Address: 0x024E5A14
    void assignForCourseSelectObjInGame(Model* model) const;

    // Address: 0x024E5AF8
    const sead::SafeString& getEnvTypeCourseStr(ActorType type) const;

protected:
    // Address: 0x024E3F20
    void enterCourseSelectImpl_();

    // Address: 0x024E5734
    void assignByTexNameAndLightMapIdx_(ModelG3D* model, const sead::SafeString& name, s32 idx_lghtmap, s32 model_light_map_index) const;

    /**
     * @param view See @c LightMapMgr::View
     * @par Address: 0x024E5B0C
    */
    void drawImpl_(const agl::lyr::RenderInfo& render_info, s32 view, bool view_dependent, const sead::Camera* camera, const sead::Projection* projection);

    // Address: 0x024E5DB0
    void drawMain_(const agl::lyr::RenderInfo& render_info);
    // Address: 0x024E5DC4
    void drawMainDRC_(const agl::lyr::RenderInfo& render_info);
    // Address: 0x024E5DD8
    void drawReflection_(const agl::lyr::RenderInfo& render_info);
    // Address: 0x024E5F60
    void drawReflectionDRC_(const agl::lyr::RenderInfo& render_info);

protected:
    u32                             _cc[4 / sizeof(u32)];
    nw::g3d::res::ResTexture*       mResTexture[cLightMapNumAll];
    nw::g3d::res::ResTextureData    mResTextureData[cLightMapNumAll];
    agl::lyr::DrawMethod            mDrawMethodMain;
    agl::lyr::DrawMethod            mDrawMethodMainDRC;
    agl::lyr::DrawMethod            mDrawMethodReflection;
    agl::lyr::DrawMethod            mDrawMethodReflectionDRC;
    agl::lght::LightMapMgr          mLightMapMgr;
    LightMapObj                         mCalcObj;
    agl::env::EnvObjMgr             mEnvObjMgr;
    bool                            mIsViewDependent;
    const sead::Camera*             mCamera;
    const sead::Projection*         mProjection;
    const sead::Camera*             mCameraDRC;
    const sead::Projection*         mProjectionDRC;
    sead::SafeArray<
        sead::SafeArray<
            s32,
            cActorType_Num
        >,
        cLightMapNum
    >                               mLightMapIndexCourse;
    sead::SafeArray<
        s32,
        cAmbColorType_Num
    >                               mAmbientLightTypeIndex;
    const void*                     mAglEnvBinary1;
    const void*                     mAglEnvBinary2;
    bool                            mOverrideModelLightMap;
};
static_assert(sizeof(LightMapMgr) == 0x52CC);
