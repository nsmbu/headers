#pragma once

#include <actor/EatCallback.h>

class Enemy;

// vtbl Address: 0x10072F9C
class EnemyEatCallback : public EatCallback
{
public:
    // Address: 0x0232F00C
    EnemyEatCallback(UniqueID owner_id);

    // Address: 0x0232F124
    bool setEatTongue(Actor* yoshi) override;
    // Address: 0x0232F208
    void setEatTongueOff(Actor* yoshi) override;
    // Address: 0x0232F28C
    bool setEatSpitOut(Actor* yoshi) override;

protected:
    // Address: 0x0232F074
    Enemy* getParentEnemyPtr_() const;
};
static_assert(sizeof(EnemyEatCallback) == sizeof(EatCallback));
