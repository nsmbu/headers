#pragma once

#include <fragment/FragmentBase.h>

#include <math/seadVector.h>

/*
IcicleDew::calcModel_()
IcicleDew::procMove_()
*/

// vtbl Address: 0x100B6260
class IcicleDew : public FragmentBase
{
public:
    // Address: 0x024B2324
    IcicleDew(sead::Heap* heap, const sead::Vector3f&);

    // Address: 0x024B262C
    void create() override;
    // Address: 0x024B2798
    void execute() override;
    // Address: 0x024B27FC
    void draw() override;
    // Address: 0x024B2848
    void destroy() override;

protected:
    // Address: 0x024B249C
    void createModel_();
};
//static_assert(sizeof(IcicleDew) == 0x60, "IcicleDew size mismatch");
