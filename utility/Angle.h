#pragma once

#include <basis/seadTypes.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

/*
Angle::tanSafe()

Angle::cDegMin
Angle::cDegMax
Angle::cRadMin
Angle::cRadMax
Angle::cAngleMaxF
Angle::cNormMax
*/

class Angle
{
public:
    Angle()
        : mValue(0)
    {
    }

    Angle(s32 value)
        : mValue(value)
    {
    }

    explicit Angle(f32 degrees)
        : mValue(static_cast<s32>(sead::Mathf::deg2idx(degrees)))
    {
    }

    Angle(const Angle& other) = default;

    operator s32() const
    {
        return mValue;
    }

    Angle& operator=(const Angle& rhs)
    {
        mValue = rhs.mValue;
        return *this;
    }

    Angle& operator+=(const Angle& rhs)
    {
        mValue += rhs.mValue;
        return *this;
    }

    Angle& operator-=(const Angle& rhs)
    {
        mValue -= rhs.mValue;
        return *this;
    }

    Angle operator+() const
    {
        return *this;
    }

    Angle operator-() const
    {
        return Angle(-mValue);
    }

    Angle operator+(const Angle& rhs)
    {
        return mValue + rhs.mValue;
    }

    Angle operator+(s32 rhs)
    {
        return mValue + rhs;
    }

    Angle operator-(const Angle& rhs)
    {
        return mValue - rhs.mValue;
    }

    Angle operator-(s32 rhs)
    {
        return mValue - rhs;
    }

    bool operator==(const Angle& rhs) const
    {
        return mValue == rhs.mValue;
    }

    bool operator==(s32 rhs) const
    {
        return mValue == rhs;
    }

    bool operator!=(const Angle& rhs) const
    {
        return mValue != rhs.mValue;
    }

    bool operator!=(s32 rhs) const
    {
        return mValue != rhs;
    }

public:
    // Address: 0x029E0EA8
    void chaseDecrease(const Angle& target, f32 ratio, const Angle& max);
    // Address: 0x029E0EE8
    void chaseDecrease(const Angle& target, f32 ratio, const Angle& max, const Angle& min);
    // Address: 0x029E116C
    void chaseDecreaseByRotDir(const Angle& target, f32 ratio, const Angle& max, const Angle& min);
    // Address: 0x029E117C
    bool chaseConstant(const Angle& target, const Angle& step);
    // Address: 0x029E1188
    bool chaseConstantByRotDir(const Angle& target, const Angle& step);

protected:
    //? These don't have symbols, they may be static internal functions in the TU:

    // Address: 0x029E0E34
    bool chaseDecrease_(s32 target, s32 distance, f32 ratio, s32 max, s32 min);
    // Address: 0x029E0F8C
    bool chaseDecreaseByRotDir_(s32 target, f32 ratio, s32 max, s32 min);
    // Address: 0x029E0DE8
    bool chaseConstant_(s32 target, s32 step);
    // Address: 0x029E0F2C
    bool chaseConstantByRotDir_(s32 target, s32 step);

protected:
    s32 mValue;
};
static_assert(sizeof(Angle) == 0x4, "Angle size mismatch");

typedef sead::Vector3<Angle> Angle3;
