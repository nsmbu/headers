#pragma once

#include <map_obj/ChibiBubbleCallback.h>

class Enemy;

// vtbl Address: 0x1007262C
class EnemyChibiBubbleCallback : public ChibiBubbleCallback
{
public:
    // Address: 0x0232AB90
    EnemyChibiBubbleCallback(Enemy* owner);

    // Address: 0x0232ABFC
    void setBubbleHit(Actor* awa) override;
    // Address: 0x0232AC3C
    void setBubbleChase(Actor* awa) override;
    // Address: 0x0232AC7C
    void setBubbleCatch(Actor* awa) override;
    // Address: 0x0232ACBC
    void setBubbleBurst(Actor* awa) override;
};
static_assert(sizeof(EnemyChibiBubbleCallback) == sizeof(ChibiBubbleCallback));
