#pragma once

#include <actor/Profile.h>
#include <distant_view/DistantViewOption.h>

#include <basis/seadTypes.h>

class IHioNode;

class DistantViewTagFactory
{
public:
    // Address: 0x022AA4C0
    DistantViewTagFactory(IHioNode* dv_mgr);

    // Address: 0x022AA4EC
    void createTag(const DistantViewOption::DvOption* file);

protected:
    // Address: 0x022AA448
    void createTagCore_(ProfileID, u32);
};
static_assert(sizeof(DistantViewTagFactory) == 1, "DistantViewTagFactory size mismatch");
