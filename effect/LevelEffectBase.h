#pragma once

#include <effect/EffectBase.h>

#include <container/seadTList.h>
#include <heap/seadDisposer.h>

// vtbl Address: 0x10058734
class LevelEffectBase : public sead::IDisposer, public EffectBase
{
    // NSMBW: Part of mEf::levelEffect_c

public:
    // Address: 0x022AB7DC
    void cleanup();

public:
    // Address: 0x022AB868
    LevelEffectBase();

    ~LevelEffectBase() override
    {
        cleanup();
    }

    // getRuntimeTypeInfoStatic()::typeInfo initialization guard variable   Address: Deleted
    // getRuntimeTypeInfoStatic()::typeInfo                                 Address: Deleted
    SEAD_RTTI_BASE(LevelEffectBase)

public:
    EffectLabel getEffectID() const
    {
        return mEffectID;
    }

    bool isActive() const
    {
        return mIsActive;
    }

    void setActive(bool active)
    {
        mIsActive = active;
    }

protected:
    sead::TListNode<LevelEffectBase*>   mNode;
    EffectLabel                         mEffectID;
    bool                                mIsActive;
};
static_assert(sizeof(LevelEffectBase) == 0x68, "LevelEffectBase size mismatch");
