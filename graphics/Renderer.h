#pragma once

#include <graphics/RenderObjLayer.h>

#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <layer/aglLayer.h>
#include <layer/aglRenderer.h>
#include <math/seadBoundBox.h>

class   Angle;
class   AnimModelBase;
class   Model;

/*
Renderer::beginPrimitiveRenderer_()
Renderer::beginPrimitiveRenderer_(agl::lyr::RenderInfo const&)
Renderer::endPrimitiveRenderer_()

Renderer::drawUnit(unsigned int, sead::Vector3<float> const&, Angle3 const&, sead::Vector3<float> const&)
Renderer::drawUnitFragment(unsigned int, sead::Vector3<float> const&, Angle3 const&, sead::Vector3<float> const&)
Renderer::drawUnitFootOrigin(unsigned int, sead::Vector3<float> const&, Angle3 const&, sead::Vector3<float> const&)
Renderer::drawUnitFootOrigin(unsigned int, sead::Vector3<float> const&, Angle const&, sead::Vector3<float> const&)
Renderer::drawLine(sead::Vector3<float> const&, sead::Vector3<float> const&, float, sead::Color4f const&)
Renderer::drawLine2(sead::Vector3<float> const&, sead::Vector3<float> const&, agl::lyr::RenderInfo const&, float, sead::Color4f const&)
Renderer::drawBoundBoxByLine(sead::BoundBox2<float> const&, float, sead::Color4f const&)
Renderer::drawDisk(sead::Vector3<float> const&, float, sead::Color4f const&)
Renderer::drawDisk(sead::Vector3<float> const&, sead::Vector2<float> const&, sead::Color4f const&)
Renderer::drawQuad(sead::Vector3<float> const&, sead::Vector2<float> const&, sead::Color4f const&)
Renderer::drawQuadOnGround(sead::Vector3<float> const&, sead::Vector2<float> const&, sead::Color4f const&)
Renderer::drawActorBC(BgCollision const&, sead::Color4f const&)
Renderer::drawBCWall(sead::Vector3<float> const&, BgCollisionData const&, sead::Color4f const&)
Renderer::drawBCHeadFoot(sead::Vector3<float> const&, BgCollisionData const&, sead::Color4f const&)
Renderer::drawCollision(Collision const&, sead::Color4f const&)
Renderer::drawRail(RailDat const*, int, float, sead::Color4f const&, float, sead::Color4f const&, float, float)
*/

namespace Mii {

class Model;

} // namespace Mii

class Renderer
{
    // createInstance()                             Address: 0x024FA650
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D2D88
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024FAE28
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D2D8C
    // SingletonDisposer_::vtbl                     Address: 0x100BDA98
    SEAD_SINGLETON_DISPOSER(Renderer)

public:
    static const s32 cDefaultRenderPass = -2;

    enum SceneType
    {
        cSceneType_Course = 0,     ///< AreaTask
        cSceneType_CourseSelect,   ///< CourseSelectTask, DarkCloudDemoScene, GameSetupScene, MultiPlayCourseSelectScene, ResultScene
        cSceneType_DemoScene,      ///< DemoTestScene
        cSceneType_Misc,           ///< CourseTask, ChallengeResultScene, WithMiiPackSelectScene

        cSceneType_Num
    };
    static_assert(sizeof(SceneType) == 0x4, "Renderer::SceneType size mismatch");

public:
    template <SceneType scene_type>
    class LayerSetter
    {
    public:
        LayerSetter(s32 layer_id)
        {
            Renderer::instance()->beginDrawStep(agl::lyr::Renderer::instance()->getLayer<RenderObjLayerBase>(layer_id), scene_type);
        }

        LayerSetter(RenderObjLayerBase* layer)
        {
            Renderer::instance()->beginDrawStep(layer, scene_type);
        }

        ~LayerSetter()
        {
            Renderer::instance()->endDrawStep();
        }
    };

    template <s32 temp_layer_id, s32 post_layer_id, SceneType scene_type>
    class LayerSwitcher
    {
    public:
        LayerSwitcher()
        {
            setLayer_(temp_layer_id);
        }

        ~LayerSwitcher()
        {
            setLayer_(post_layer_id);
        }

    protected:
        void setLayer_(s32 layer_id)
        {
            Renderer::instance()->endDrawStep();
            Renderer::instance()->beginDrawStep(agl::lyr::Renderer::instance()->getLayer(layer_id), scene_type);
        }
    };

public:
    // Address: 0x024FA5A0
    Renderer();
    // Address: 0x024FA6D0
    ~Renderer();

    // Address: 0x024FA748
    void setDrawArea(const sead::BoundBox2f& box);

    // Address: 0x024FA76C
    void calcMainGame();

    // Address: 0x024FAA50
    void beginDrawStep(const agl::lyr::Layer* layer, SceneType scene_type);
    // Address: 0x024FAB4C
    void endDrawStep();

    // Address: 0x024FAB58
    void drawModel(Model* model);
    // Address: 0x024FAC98
    void drawModel(AnimModelBase* model);
    // Address: 0x024FACA0
    void drawModel(Mii::Model* model);

    // Address: 0x024FAD28
    void drawUnit(u32 unit, const sead::Vector3f& pos, const Angle& angle, const sead::Vector3f& scale);
    // Address: 0x024FADD8
    void drawUnitFragment(u32 unit, const sead::Vector3f& pos, const Angle& angle, const sead::Vector3f& scale);

protected:
    sead::BoundBox2f        mViewBoundBox;
    sead::OrthoProjection   mProjection3D;
    sead::OrthoCamera       mCamera3D;
    RenderObjLayerBase*     mLayer;
    s32                     mDefaultOpaRenderPass;
    s32                     mDefaultXluRenderPass;
    sead::OrthoProjection   mProjectionFinalKoopa;
    sead::OrthoCamera       mCameraFinalKoopa;
};
static_assert(sizeof(Renderer) == 0x234, "Renderer size mismatch");
