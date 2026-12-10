#pragma once

#include <system/Parameter.h>

class DistantViewParamMgr : public IParamMgr
{
public:
    DistantViewParamMgr()
    {
    }

    // Address: 0x022AA0D0
    void import(const u8* file, u32 size) override;

    // Address: 0x022A9ED8
    ParamBase* find_(const char* name);

protected:
    // Address: 0x022A9FD4
    void importImpl_(sead::ReadStream& stream);
};
static_assert(sizeof(DistantViewParamMgr) == sizeof(IParamMgr), "DistantViewParamMgr size mismatch");
