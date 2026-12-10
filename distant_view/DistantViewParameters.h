#pragma once

#include <distant_view/DistantViewParamMgr.h>

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

class IHioNode;

// vtbl Address: 0x100584D4
class DistantViewParameters : public sead::IDisposer
{
public:
    // Address: 0x022A98DC
    DistantViewParameters(IHioNode* dv_mgr, sead::Vector3f* bg_pos, const sead::SafeString& dv_name);
    // Address: 0x022A9DE0
    ~DistantViewParameters() override { }

    const sead::Vector2f& getProjOffset() const { return *mProjOffset; }
    s32 getTypeDirY() const { return *mTypeDirY; }
    f32 getMagnifProjOffsetY() const { return *mMagnifProjOffsetY; }
    f32 getMagnifCameraPosY() const { return *mMagnifCameraPosY; }
    const sead::Vector2f& getIndirectScrollSpd() const { return *mIndirectScrollSpd; }

    // Address: 0x022A9D54
    void calcModelMtx(sead::Matrix34f* model_mtx) const;

protected:
    DistantViewParamMgr       mParamList;
    ParamVec2               mProjOffset;
    ParamU32                mTypeDirY;
    ParamF32                mMagnifProjOffsetY;
    ParamF32                mMagnifCameraPosY;
    ParamF32                mModelOffsetX;
    ParamF32                mModelOffsetY;
    ParamF32                mModelOffsetZ;
    ParamVec2               mIndirectScrollSpd;
    const sead::Vector3f*   mBgPos;
};
static_assert(sizeof(DistantViewParameters) == 0x16C, "DistantViewParameters size mismatch");
