#pragma once

#include <basis/seadTypes.h>

class InterpolateRatio
{
public:
    // Address: 0x024D7F1C
    InterpolateRatio();

    // Address: 0x024D7FE0
    void initialize(f32 duration);
    // Address: 0x024D7FB8
    void finalize();
    // Address: 0x024D7F94
    void reset();
    // Address: 0x024D8054
    void calc();

    f32 getRatioSrc() const
    {
        return mRatioSrc;
    }

    f32 getRatioTrg() const
    {
        return mRatioTrg;
    }

    bool isActive() const
    {
        return mIsActive;
    }

protected:
    // Address: 0x024D7F94
    void reset_();

    // Address: 0x024D7F78
    static bool isZero_(f32 v);

protected:
    f32     mRatioSrc;
    f32     mRatioTrg;
    f32     mCounter;
    f32     mInvDuration;
    bool    mIsActive;
};
static_assert(sizeof(InterpolateRatio) == 0x14, "InterpolateRatio size mismatch");
