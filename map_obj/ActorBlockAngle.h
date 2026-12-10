#pragma once

#include <map_obj/ActorBlockBase.h>

// vtbl Address: 0x100E6438
class ActorBlockAngle : public ActorBlockBase
{
    SEAD_RTTI_OVERRIDE(ActorBlockAngle, ActorBlockBase)

public:
    // Address: 0x0269D9BC
    ActorBlockAngle(const ActorCreateParameter& param);
    // Address: 0x0269E534
    virtual ~ActorBlockAngle() { }

    // Address: 0x0269DE6C
    bool initial();

protected:
    // Address: 0x0269DA20
    bool draw() override;

public:
    // Address: 0x0269DBB4
    sead::Vector3f getItemAppearPos() override;
    // Address: 0x0269DC6C
    void executeParentType() override;

};
static_assert(sizeof(ActorBlockAngle) == 0x1CD0, "ActorBlockAngle size mismatch");
