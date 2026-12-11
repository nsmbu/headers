#pragma once

#include <heap/seadDisposer.h>

/*
BgGlobal::create(sead::Heap*)
BgGlobal::onlyOneSetup_(sead::Heap*)
BgGlobal::setEnvironment_()
BgGlobal::loadCourseData_()
BgGlobal::expandUnit(sead::Heap*)
BgGlobal::getEnvironment(int, int) const
BgGlobal::getNeedHeapSizeOfLayer()
BgGlobal::getUnitHeadData(int, int, unsigned short) const
BgGlobal::getUnitP(int, int, unsigned short) const
BgGlobal::getCourseDataP(int, int) const
BgGlobal::onlyOneDestroy() const
BgGlobal::freeOneGetBuff(unsigned short, int) const
BgGlobal::getOneGetBuff(unsigned short, unsigned short, int) const
BgGlobal::setOneGetBuff(unsigned short, unsigned short, int, unsigned short) const
*/

class BgUnit;

class BgGlobal
{
    // createInstance()                             Address: 0x0268E0EC
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101DAFC0
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0268EA04
    // SingletonDisposer_::sStaticDisposer          Address: 0x101DAFC4
    // SingletonDisposer_::vtbl                     Address: 0x100E53D8
    SEAD_SINGLETON_DISPOSER(BgGlobal)

public:
    // Address: 0x0268DE20
    BgGlobal();

    // Address: 0x0268E970
    BgUnit* getBgUnitP(s32 file, s32 layer) const;
};
//static_assert(sizeof(BgGlobal) == 0x3E0, "BgGlobal size mismatch");
