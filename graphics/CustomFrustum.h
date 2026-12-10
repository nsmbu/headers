#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>

#include <nw/g3d/g3d_ShapeObj.h>

namespace sead {

class Camera;
class PerspectiveProjection;

}

class CustomFrustum
{
protected:
    struct Plane
    {
        Plane()
            : normal(sead::Vector3f::ex)
            , distance(0.0f)
        {
        }

        sead::Vector3f  normal;
        f32             distance;
    };
    static_assert(sizeof(Plane) == 0x10);

public:
    // Address: 0x024D78A4
    CustomFrustum();

    nw::g3d::ViewVolume& getViewVolume() { return mViewVolume; }
    const nw::g3d::ViewVolume& getViewVolume() const { return mViewVolume; }

    // Address: 0x024D7910
    void calc(const sead::Camera& camera, const sead::PerspectiveProjection& projection);

    // Address: 0x024D7D8C
    bool isIntersectSphere(const sead::Vector3f& pos, f32 radius) const;
    // Address: 0x024D7DDC
    bool isIntersectBoundBox(const sead::Vector3f& min, const sead::Vector3f& max) const;

protected:
    sead::UnsafeArray<Plane, 4> mPlane;
    nw::g3d::ViewVolume         mViewVolume;
};
static_assert(sizeof(CustomFrustum) == 0xC0, "CustomFrustum size mismatch");
