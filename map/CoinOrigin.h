#pragma once

#include <utility/Angle3.h>

#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <heap/seadDisposer.h>
#include <layer/aglDrawMethod.h>

class Model;

// vtbl Address: 0x100E5EB8
class CoinOrigin : public sead::IDisposer
{
    // createInstance()                             Address: 0x0269873C
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101DB040
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0269928C
    // SingletonDisposer_::sStaticDisposer          Address: 0x101DB044
    // SingletonDisposer_::vtbl                     Address: 0x100E5F74
    SEAD_SINGLETON_DISPOSER(CoinOrigin)

public:
    // Address: 0x02698624
    CoinOrigin();
    // Address: 0x02699370
    ~CoinOrigin() override;

    // Address: 0x026987C8
    void prepare(sead::Heap* heap);

    // Address: 0x02698BEC
    void areaIn();
    // Address: 0x02698DA0
    void areaOut();

    // Address: 0x02698DB0
    void execute();
    // Address: 0x02698DE4
    void gather();

    // Address: 0x02698EC4
    void draw(const agl::lyr::RenderInfo& render_info);

    const Angle& getCoinAngle() const
    {
        return mCoinAngle;
    }

    Angle3 getCoinRotation() const
    {
        return Angle3(0, mCoinAngle, 0);
    }

protected:
    // Address: 0x026988F0
    void updateModel_();

protected:
    Angle                   mCoinAngle;
    Model*                  mModelCoin;
    Model*                  mModelBlueCoin;
    sead::OrthoProjection   mProjection;
    sead::OrthoCamera       mCamera;
    agl::lyr::DrawMethod    mDrawMethod;
};
static_assert(sizeof(CoinOrigin) == 0x170, "CoinOrigin size mismatch");
