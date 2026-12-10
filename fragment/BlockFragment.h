#pragma once

#include <fragment/FragmentBase.h>

#include <math/seadVector.h>

/*
BlockFragment::setPanelNo_(BlockFragment::FragmentInfo*, unsigned int)
BlockFragment::calcSpeedY_(sead::Vector3<float>&, float, float)
BlockFragment::moveScaleDown_()

cFragmentDataPointer
cGravity
cMaxXSpeed
cMaxYSpeed
cMoveDataNormalPattern1
cMoveDataNormalPattern2
*/

// vtbl Address: 0x100b5E7C
class BlockFragment : public FragmentBase
{
public:
    // Address: 0x024AF8C0
    BlockFragment(sead::Heap* heap, const sead::Vector3f&, u32, s8);

    // Address: 0x024AFA80
    void create() override;
    // Address: 0x024AFE58
    void execute() override;
    // Address: 0x024B008C
    void draw() override;
};
//static_assert(sizeof(BlockFragment) == 0x10C, "BlockFragment size mismatch");
