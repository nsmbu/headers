#pragma once

#include <audio/cafe/seadAudioSystemCafe.h>

// vtbl Address: 0x1017C0F0
class AudAudioSystem : public sead::AudioSystemCafe
{
    // No RTTI override

public:
    // Address: 0x029B1C10
    AudAudioSystem();
    // Address: 0x029B1CA8
    ~AudAudioSystem() override;
};
// static_assert(sizeof(AudAudioSystem) == 0x1C8, "AudAudioSystem size mismatch");
