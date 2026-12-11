#pragma once

#include <collision/DrcTouchCallBack.h>

// vtbl Address: 0x101693FC
class PlayerDrcTouchCallback : public DrcTouchCallBack
{
public:
    // Address: 0x029117C0
    bool startTouchCollision(Collision* cc, const sead::Vector2f& pos) override;
    void startTouchCollisionSe(Collision* cc, const sead::Vector2f& pos) override { }

    bool startTouchObjBg(ObjBgBase* bg_collision, const sead::Vector2f& pos) override { return false; }
};
static_assert(sizeof(PlayerDrcTouchCallback) == sizeof(DrcTouchCallBack), "PlayerDrcTouchCallback size mismatch");
