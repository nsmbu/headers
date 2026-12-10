#pragma once

#include <collision/BgCrossCallBack.h>

class BgCollision;

// TODO: be VERY sure of this (verityfy)

// vtbl Address: 0x10041A30
class BgCrossStatusCheckCallBack : public BgCrossCallBack
{
public:
    BgCrossStatusCheckCallBack(BgCollision* bc)
        : mBgCollisionCheck(bc)
    {
    }

    // Address: 0x02197C14
    bool PointCheckCallBack(const PointCheckResult& hit_res) override { return true; }
    // Address: 0x02197B4C
    bool LineCheckCallBack(const LineCheckResult& hit_res) override;

protected:
    BgCollision*  mBgCollisionCheck;
};
static_assert(sizeof(BgCrossStatusCheckCallBack) == 0x8, "BgCrossStatusCheckCallBack size mismatch");
