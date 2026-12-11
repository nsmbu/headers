#pragma once

#include <prim/seadSafeString.h>

namespace sead {

class ReadStream;

}

class EnvSettingLoader
{
public:
    // Address: 0x024DD29C
    static void loadAndSetup(const sead::SafeString& path, sead::Heap* heap = nullptr);
    // Address: 0x024DD1C0
    static void readAndSetup(sead::ReadStream& stream, sead::Heap* heap);
};
