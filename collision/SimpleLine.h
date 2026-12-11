#pragma once

#include <collision/BgCollision.h>

#include <geom/seadLine.h>
#include <geom/seadSphere.h>
//#include <geom/seadRay.h>
#include <math/seadMatrix.h>

class SimpleLine
{
public:
    // Address: 0x021AF714
    SimpleLine();
    // Address: 0x021AF794
    SimpleLine(const sead::Vector2f& p0, const sead::Vector2f& p1);

    const sead::Segment2f& getSegment() const
    {
        return mSegment;
    }

    // Address: 0x021AF824
    void rotate(s32, const sead::Vector2f&);

    // Address: 0x021AF960
    void rotate(const sead::Matrix22f&, const sead::Vector2f&);

    // Address: 0x021AFA80
    bool checkCross(sead::Vector2f*, const sead::Vector2f&, const sead::Vector2f&) const;

    // Address: 0x021AFC2C
    //bool checkCross(sead::Vector2f*, const sead::Line2f& line) const;

    // Address: 0x021AFDB4
    //bool checkCross(sead::Vector2f*, const sead::Ray2f& ray) const;

    // Address: 0x021AFF3C
    bool checkCrossSphere(sead::Vector2f*, const sead::Sphere2f& sphere) const;

    // Address: 0x021B0044
    void extend(const BgCollisionData* bg_collision, Dir collision_dir, bool, bool);

    // Address: 0x021B0770
    bool checkBetween(const sead::Vector2f&) const;

    // Address: 0x021B08AC
    bool checkParallel(const sead::Vector2f&, const sead::Vector2f&) const;

protected:
    sead::Segment2f mSegment;
};
static_assert(sizeof(SimpleLine) == 0x10, "SimpleLine size mismatch");
