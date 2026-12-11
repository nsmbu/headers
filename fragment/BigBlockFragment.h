#pragma once

#include <fragment/FragmentBase.h>

#include <math/seadVector.h>

/*
deleted?
BigBlockFragment::setKazanEffect_()

cResName
*/

// vtbl Address: 0x100B5CEC
class BigBlockFragment : public FragmentBase
{
public:
    // Address: 0x024AE314
    BigBlockFragment(sead::Heap* heap, const sead::Vector3f&, u32);

    // 024aeb3c
    void create() override;
    // 024af39c
    void execute() override;
    // 024af430
    void draw() override;
    // 024af850
    void destroy() override;

protected:
    // Address: 0x024AE55C
    void createModel_();

    // Address: 0x024AE9CC
    void calcModel_();

    // Address: 0x024AF11C
    void procMove_();
};
//static_assert(sizeof(BigBlockFragment) == 0xD4, "BigBlockFragment size mismatch");
