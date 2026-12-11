#pragma once

#include <common/aglTextureData.h>
#include <common/aglTextureSampler.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include <nw/g3d/res/g3d_ResFile.h>

class TexQuadBase
{
public:
    // Address: 0x02500304
    TexQuadBase();

    // Address: 0x02500388
    static void loadTexture(const sead::SafeString& archiveName, const sead::SafeString& textureName, agl::TextureData* texture, nw::g3d::res::ResFile** res, agl::TextureSampler* sampler);

protected:
    sead::Matrix34f mMatrix;
};
static_assert(sizeof(TexQuadBase) == 0x30, "TexQuadBase size mismatch");
