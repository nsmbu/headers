#pragma once

#include <basis/seadTypes.h>

/**
 * @brief Defines categories of Bg collision.
 * @note Higher value = higher priority.
 */
enum BgCollisionCat
{
    cBgCollisionCat_WaterGeyser = 0,
    cBgCollisionCat_Ice,
    cBgCollisionCat_Quicksand,
    cBgCollisionCat_Normal,
    cBgCollisionCat_BgUnit,
    cBgCollisionCat_PairObjChild,
    cBgCollisionCat_Num
};
static_assert(sizeof(BgCollisionCat) == 4, "BgCollisionCat size mismatch");
static_assert(cBgCollisionCat_Num == 6);
