#pragma once

#include <collision/LineObjBg.h>
#include <collision/UnitPolygonObjBg.h>
#include <collision/WireBitFlag.h>

#include <heap/seadDisposer.h>

class UnitObjBgMgr
{
    // createInstance()                             Address: 0x021B1014
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101C9650
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x021B1878
    // SingletonDisposer_::sStaticDisposer          Address: 0x101C9654
    // SingletonDisposer_::vtbl                     Address: 0x10042BB8
    SEAD_SINGLETON_DISPOSER(UnitObjBgMgr)

public:
    // Address: 0x021B0BD8
    UnitObjBgMgr();

    // Address: 0x021B1094
    void initNormalUnit(const sead::Vector2f& pos, u8 layer, const WireBitFlag8& collision_mask);

    /**
     * @brief Slope bottom
     * @par Address: 0x021B1438
     */
    void initSakaShitaUnit(const sead::Vector2f& pos, u8 layer, const WireBitFlag8& collision_mask);

    /**
     * @brief Reverse slope top
     * @par Address: 0x021B1690
     */
    void initTenjyouUeUnit(const sead::Vector2f& pos, u8 layer, const WireBitFlag8& collision_mask);

    ObjBgBase* getBgCollision() const
    {
        return mBgCollision;
    }

protected:
    u8                                      mLayer;
    sead::BitFlag8                          mCollisionMask;
    s8                                      _12;
    sead::Vector3f                          mPos;
    LineObjBgBase::LineObjBgParameter       mInitArgLine;
    PolygonObjBgBase::PolygonObjBgParameter mInitArgTriangle;
    PolygonObjBgBase::PolygonObjBgParameter mInitArgQuad;
    LineObjBg<1>                            mLineBgCollision;
    UnitTriangleObjBg                       mTriangleBgCollision;
    UnitQuadObjBg                           mQuadBgCollision;
    ObjBgBase*                              mBgCollision;
  //u32                                     _70C[4 / sizeof(u32)];  // Alignment???
};
static_assert(sizeof(UnitObjBgMgr) == 0x710, "UnitObjBgMgr size mismatch");
