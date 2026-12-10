#pragma once

#include <basis/seadTypes.h>

/*
PlayRecord::PlayRecord()
PlayRecord::PlayRecord()
PlayRecord::clear()
PlayRecord::addTotalCoinNum(unsigned int)
PlayRecord::addTotalStarCoinNum(unsigned int)
PlayRecord::countUpCourseClearCount()
PlayRecord::countUpClapCount()
PlayRecord::countUpCarryPlayerCount()
PlayRecord::countUpCombiHipAttackCount()
PlayRecord::countUpShadowkunCaptureCount()
PlayRecord::countUpItemGetCount()
PlayRecord::addYoshiGoalCount(unsigned int)
PlayRecord::addChibiYoshiGoalCount(unsigned int)
PlayRecord::addGoalPoleTopCount(unsigned int)
PlayRecord::addGoalFireworksCount(unsigned int)
PlayRecord::countUpThreeUpMoonGetCount()
PlayRecord::setByBuffer(unsigned char const*)
PlayRecord::swapEndian_(PlayRecord::Data*)
PlayRecord::sanitize_()
PlayRecord::saveToBuffer(unsigned char*)
*/

class PlayRecord
{
public:
    // Address: 0x024C4404
    void countUpKuriboPressCount();

protected:
    u32 mCoinNum;
    u32 mStarCoinNum;
    u32 mGoalNum;
    u32 mClapNum;
    u32 mBlockMakeWalkDist;     ///< Quantized value, to dequantize: value / 100 * 16
    u32 mBlockMakeMiniWalkDist; ///< Quantized value, to dequantize: value / 100 * 16
    u32 mShadowCatchNum;
    u32 mKuriboFumiNum;
    u32 mItemGetNum;
    u32 mGoalYoshiNum;
    u32 mGoalChibiYoshiNum;
    u32 mGoal1UpNum;
    u32 mGoalHanabiNum;
    u32 mMoon3UpNum;
};
static_assert(sizeof(PlayRecord) == 0x38, "PlayRecord size mismatch");
