#pragma once

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

/*
CalcUtil::calcHermiteRatio(float)
CalcUtil::getAddSpeed(float, float, float, float, float)
CalcUtil::calcHermiteSpeed(float, float, float, float, float, float)
CalcUtil::chaseHermite(float*, float, float, float, float, float)
CalcUtil::setRotY(sead::Matrix34<float>*, Angle const&)
CalcUtil::setRotX(sead::Matrix34<float>*, Angle const&)
CalcUtil::setRotZ(sead::Matrix34<float>*, Angle const&)
CalcUtil::mulRotY(sead::Matrix34<float>*, Angle const&)
CalcUtil::mulRotZ(sead::Matrix34<float>*, Angle const&)
CalcUtil::mulRotX(sead::Matrix34<float>*, Angle const&)
CalcUtil::mulRotZXY(sead::Matrix34<float>*, Angle3 const&)
CalcUtil::toSeadMtx(sead::Matrix34<float>*, nn::util::MatrixRowMajor4x3f const&)
CalcUtil::toNWMtx(nn::util::MatrixRowMajor4x3f*, sead::Matrix34<float> const&)
CalcUtil::getLytTo3DPos(sead::Vector3<float>&)
CalcUtil::toRot(Angle3*, sead::Matrix34<float>&)
CalcUtil::getScale(sead::Vector3<float>*, sead::Matrix34<float> const&)
CalcUtil::targetAngleY(sead::Vector3<float> const&, sead::Vector3<float> const&)
CalcUtil::addCalcPos(sead::Vector3<float>*, sead::Vector3<float> const&, float, float, float)
CalcUtil::addCalcPosFrame(sead::Vector3<float>*, sead::Vector3<float> const&, float, float, float)
CalcUtil::addCalcPos2D(sead::Vector2<float>*, sead::Vector2<float> const&, float, float, float)
CalcUtil::convertToCheckSum(unsigned int)
CalcUtil::convertToCheckSum(float)
CalcUtil::convertToCheckSum(sead::Vector2<float> const&)
CalcUtil::convertToCheckSum(sead::Vector3<float> const&)
CalcUtil::checkCRC(void const*, unsigned int)
CalcUtil::calcCRC(void*, unsigned int)
*/

// NSMBW: sLib + dGameCom
class CalcUtil
{
public:
    template <typename T>
    static T calcTimer(T* value)
    {
        if (*value != 0)
        (*value)--;
            return *value;
    }

    static u32 absAngle(s32 value)
    {
        if (value >= 0)
            return value;
        else if (value == static_cast<s32>(-sead::Mathi::cHalfRoundIdx))
            return sead::Mathu::cHalfRoundIdx;
        else
            return -value;
    }

    // Address: 0x029E11FC
    static f32 addCalc(f32*, f32, f32, f32, f32);

    // Address: 0x029E1718
    static void get3DPosToLyt(sead::Vector3f& pos);
};
