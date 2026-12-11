#pragma once

#include <basis/seadTypes.h>

class GameMode
{
public:
    enum Mode
    {
        cMode_Story = 0,
        cMode_BoostRush,
        cMode_CoinBattle,
        cMode_CoinEdit,
        cMode_Challenge,
        cMode_Num
    };
    static_assert(sizeof(Mode) == 0x4, "GameMode::Mode size mismatch");

public:
    Mode getMode() const
    {
        return mMode;
    }

    /**
     * @param mode See @c GameMode::Mode
     * @par Address: 0x024C28D8
     */
    void setDataForReplay(u8 mode);

    // Address: 0x024C28EC
    bool isWithMiiMode() const;

    // Address: 0x024C2910
    bool isNecessaryToWithMiiModeDatabase() const;

    // Address: 0x024C2924
    bool isNecessaryToDvMii() const;

protected:
    Mode mMode;
};
static_assert(sizeof(GameMode) == 0x4, "GameMode size mismatch");
