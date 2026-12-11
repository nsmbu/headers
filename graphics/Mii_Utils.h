#pragma once

#include <game/PlayerInfo.h>

/*
Mii::Utils::getName(sead::BufferedSafeStringBase<char16_t>*, nn::mii::CharInfoElement const&)
Mii::Utils::getFavoriteColor(nn::mii::CharInfoElement const&)
Mii::Utils::getFavoriteColor(nn::mii::FavoriteColor)
Mii::Utils::getGender(nn::mii::CharInfoElement const&)
Mii::Utils::getHeightAndBuild(int*, int*, nn::mii::CharInfoElement const&)
Mii::Utils::getSkinColor(nn::mii::CharInfoElement const&)
Mii::Utils::getSkinColor(int)
Mii::Utils::getStoreDataFromSelectID(nn::mii::CharInfoElement*, PlayerInfo::MiiSelectID const&)
*/

struct FFLStoreData;

namespace Mii {

class Utils
{
public:
    // Address: 0x024ECF98
    static bool getMiiStoreData(FFLStoreData* store_data, const PlayerInfo::MiiSelectID& select_id);
};

} // namespace Mii
