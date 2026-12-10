#pragma once

#include <basis/seadTypes.h>

struct PointCheckResult;
struct LineCheckResult;

class BgCrossCallBack
{
public:
    virtual bool PointCheckCallBack(const PointCheckResult& hit_res) { return true; }
    virtual bool LineCheckCallBack(const LineCheckResult& hit_res) { return true; }
};
static_assert(sizeof(BgCrossCallBack) == 0x4, "BgCrossCallBack size mismatch");
