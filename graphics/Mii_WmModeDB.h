#pragma once

#include <heap/seadDisposer.h>

/*
Mii::WmModeDB::MiiModelInfo::calc()
Mii::WmModeDB::MiiModelInfo::blink_()
Mii::WmModeDB::clearModelDB_()
Mii::WmModeDB::createOfficialMiiDB_(sead::Heap*, sead::Heap*)
Mii::WmModeDB::createRandomMiiDB_(sead::Heap*, sead::Heap*)
Mii::WmModeDB::destroy()
Mii::WmModeDB::destroyModelDB_()
Mii::WmModeDB::calc(Mii::Model*)
Mii::WmModeDB::entryToModelDB_(Mii::Model*)
Mii::WmModeDB::createHiddenMiiDB_(sead::Heap*, sead::Heap*)
Mii::WmModeDB::checkUsableSelectID_(PlayerInfo::MiiSelectID const&)
Mii::WmModeDB::getMiiModelRandom()
Mii::WmModeDB::getMiiModel(int)
Mii::WmModeDB::releaseMiiModel(Mii::Model*)
Mii::WmModeDB::storeDvMii(sead::FixedPtrArray<Mii::Model, 15>*, int)
Mii::WmModeDB::releaseDvMii(sead::FixedPtrArray<Mii::Model, 15>*)
*/

namespace Mii {

// vtbl Address: 0x100BC790
class WmModeDB
{
    // createInstance()                             Address: 0x024ED434
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D2D18
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024EDEE8
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D2D1C
    // SingletonDisposer_::vtbl                     Address: 0x100BC7D8
    SEAD_SINGLETON_DISPOSER(WmModeDB)

public:
    struct Model; // TODO: is this real

public:
    // Address: 0x024ED388
    WmModeDB();
    // Address: 0x024EE0E8
    virtual ~WmModeDB();

    // Address: 0x024EDAA0
    void prepare(sead::Heap* heap);
};

} // namespace Mii
