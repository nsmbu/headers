#pragma once

#include <actor/ChibiEatCallback.h>

class Enemy;

// vtbl Address: 0x10072738
class EnemyChibiEatCallback : public ChibiEatCallback
{
public:
    // Address: 0x0232ADAC
    EnemyChibiEatCallback(UniqueID owner_id);

    // Address: 0x0232AEAC
    bool isEatEnable() override;
    // Address: 0x0232AFB0
    Actor* setEatIn(Actor* chibi_yoshi) override;
    // Address: 0x0232B01C
    void setEatSpitOut(Actor* chibi_yoshi) override;

protected:
    // Address: 0x0232AE14
    Enemy* getParentEnemyPtr_() const;
};
static_assert(sizeof(EnemyChibiEatCallback) == sizeof(ChibiEatCallback));
