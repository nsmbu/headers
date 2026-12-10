#pragma once

#include <fragment/FragmentBase.h>

#include <math/seadVector.h>

/*
IceFragment::initIceFragment_()
IceFragment::calcModel_()
IceFragment::procMove_()
cModelName
cResName
*/

// vtbl Address: 0x100B61D8
class IceFragment : public FragmentBase
{
public:
    // Address: 0x024B1B84
    IceFragment(sead::Heap* heap, const sead::Vector3f&, const sead::Vector3f&, const sead::Vector3f&, u32);

    // Address: 0x024B1FA4
    void create() override;
    // Address: 0x024B20D0
    void execute() override;
    // Address: 0x024B2120
    void draw() override;
    // Address: 0x024B231C
    void destroy() override;

protected:
    // Address: 0x024B1D60
    void createModel_();
};
//static_assert(sizeof(IceFragment) == 0x6C, "IceFragment size mismatch");
