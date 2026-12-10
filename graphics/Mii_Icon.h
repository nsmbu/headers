#pragma once

#include <graphics/CaptureData.h>

/*
Mii::Icon::Icon(CaptureData::Config const&)
Mii::Icon::Icon(CaptureData::Config const&)
Mii::Icon::prepare(sead::Heap*)
*/

namespace Mii {

class Model;

class Icon : public sead::IDisposer, public CaptureData
{
public:
    Icon()
    {
    }

    ~Icon() override
    {
        destroy();
    }

    // Address: 0x024E9708
    void prepare(sead::Heap* heap, const Config& info);
    // Address: 0x024E9904
    void destroy();

    // Address: 0x024E9868
    bool entryMiiInfo(const Mii::Model* model);
};
static_assert(sizeof(Icon) == 0x460, "Mii::Icon size mismatch");

} // namespace Mii
