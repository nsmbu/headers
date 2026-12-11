#pragma once

#include <fragment/FragmentBase.h>

#include <math/seadVector.h>

/*
ChainFragment::initPos_()
ChainFragment::initSpeed_()
ChainFragment::initAngle_()
cFoewardChainZpos
*/

// vtbl Address: 0x100B5F54
class ChainFragment : public FragmentBase
{
public:
    // Address: 0x024B03D8
    ChainFragment(sead::Heap* heap, const sead::Vector3f&, u32);

    // Address: 0x024B0A6C
    void create() override;
    // Address: 0x024B0DC8
    void execute() override;
    // Address: 0x024B0E18
    void draw() override;

protected:
    // Address: 0x024B0588
    void createMdl_();
    // Address: 0x024B0AE0
    void moveProc_();
    // Address: 0x024B0C94
    void calcMdl_();
};
//static_assert(sizeof(ChainFragment) == 0x150, "ChainFragment size mismatch");
