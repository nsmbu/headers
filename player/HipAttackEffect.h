#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>

class AnimModelBase;
typedef AnimModelBase AnimModel;

class HipAttackEffect
{
public:
    enum ModelType
    {
        cModelType_FB,
        cModelType_Rainbow,

        cModelType_Num
    };
    static_assert(cModelType_Num == 2);

public:
    // Address: 0x02977068
    HipAttackEffect();

    // Address: 0x029770EC
    void createModel();
    // Address: 0x02977360
    void update();
    // Address: 0x029774B4
    void draw();

    // Address: 0x02977590
    void setActiveHipAttackEffect(const sead::Vector3f& pos);

protected:
    sead::SafeArray<AnimModel*, cModelType_Num> mModel;
    sead::Vector3f                              mPosition;
    bool                                        mIsEnable;
};
static_assert(sizeof(HipAttackEffect) == 0x18, "HipAttackEffect size mismatch");
