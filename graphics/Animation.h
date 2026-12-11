#pragma once

#include <graphics/FrameControl.h>

// vtbl Address: 0x100B9AB8
class Animation
{
public:
    // Address: 0x024D4740
    Animation();

    virtual void update() = 0;

    // Address: 0x024D4794
    void procFrame();

    FrameControl& getFrameControl() { return mFrameControl; }
    const FrameControl& getFrameControl() const { return mFrameControl; }

protected:
    FrameControl mFrameControl;
};
static_assert(sizeof(Animation) == 0x20, "Animation size mismatch");
