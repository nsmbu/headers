#pragma once

#include <actor/ActorBase.h>

// vtbl Address: 0x1018AFCC
class BgCenter : public ActorBase
{
    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: 0x101EA7B8
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: 0x101EA7BC
    SEAD_RTTI_OVERRIDE(BgCenter, ActorBase)

public:
    // Address: 0x029DB034
    BgCenter(const ActorCreateParameter& param);
    // Address: 0x029DB1A0
    ~BgCenter() override { }

    const sead::Vector3f& getPos() const
    {
        return mPos;
    }

protected:
    sead::Vector3f mPos;
};
static_assert(sizeof(BgCenter) == 0x5C, "BgCenter size mismatch");
