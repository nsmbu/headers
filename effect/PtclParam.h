#pragma once

#include <heap/seadHeap.h>

struct PtclParam
{
    s32 emitter_set_id;
    f32 scale;
    f32 transX;
    f32 transY;
    f32 transZ;

    bool isDefault() const
    {
        return scale == 1.0f &&
               transX == 0.0f &&
               transY == 0.0f &&
               transZ == 0.0f;
    }
};
static_assert(sizeof(PtclParam) == 0x14, "PtclParam size mismatch");

class PtclParamMgr
{
public:
    // Address: 0x022AF57C
    PtclParamMgr();

    // Address: 0x022AF5BC
    void initialize(sead::Heap* heap);

    // Address: 0x022AF650
    const PtclParam* getPtclParam(s32 index) const;

protected:
    const PtclParam*    mParam;
    u32                 mParamNum;
};
static_assert(sizeof(PtclParamMgr) == 0x8, "PtclParamMgr size mismatch");
