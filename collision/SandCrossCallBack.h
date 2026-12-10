#pragma once

#include <collision/BgCrossCallBack.h>

// vtbl Address: 0x100428A8
class SandCrossCallBack : public BgCrossCallBack
{
public:
    // Address: 0x021AF6AC
    bool PointCheckCallBack(const PointCheckResult& hit_res) override;
    // Address: 0x021AF6E0
    bool LineCheckCallBack(const LineCheckResult& hit_res) override;
};
static_assert(sizeof(SandCrossCallBack) == sizeof(BgCrossCallBack), "SandCrossCallBack size mismatch");
