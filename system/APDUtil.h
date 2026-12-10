#pragma once

#include <basis/seadTypes.h>

/**
 * @brief Auto Power Down utilities
 */
class APDUtil
{
public:
    /**
     * @return Time until auto-power-down in hours.
     * @par Address: 0x029C4CA8
     */
    static u32 getAPDPeriod();

    // Address: 0x029C4D34
    static void setDimmingEnable(bool enable);

    // Address: 0x029C4DA8
    static bool isDimmingEnable();
};
