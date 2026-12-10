#pragma once

#include <container/seadObjList.h>
#include <heap/seadDisposer.h>

namespace Mii {

// vtbl Address: 0x100BBE24
class SlotMgr : public sead::IDisposer
{
public:
    // Address: 0x024ECA98
    SlotMgr();

    ~SlotMgr() override
    {
        destroy();
    }

    // Address: 0x024ECDDC
    bool initialize();
    // Address: 0x024ECF34
    void destroy();

protected:
    u32 mSlotNum;
    u32 mSlot[0x5E8 / sizeof(u32)]; // TODO: sead::FixedObjList<Mii::Slot, 62>
};
static_assert(sizeof(SlotMgr) == 0x5FC, "Mii::SlotMgr size mismatch");

} // namespace Mii
