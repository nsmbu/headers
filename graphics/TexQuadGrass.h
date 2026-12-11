#pragma once

#include <graphics/TexQuadParticle.h>

/*
TexQuadGrass::prepare(sead::SafeStringBase<char> const&)
TexQuadGrass::draw()
TexQuadGrass::updateVertexArray()
TexQuadGrass::calc()
TexQuadGrass::drawTexQuad()
TexQuadGrass::~TexQuadGrass()
*/

class TexQuadGrass : public TexQuadParticle
{
public:
    enum DecorationType : u8
    {
        cDecoration_Grass       = 0,
        cDecoration_FlowerStem  = 1,
        cDecoration_Flower      = 2,
        cDecoration_Butterfly   = 3
    };

public:
    // Address: 0x02503ABC
    void create(agl::TextureData* tex1, agl::TextureData* tex2, agl::TextureData* tex3, agl::TextureData* tex4, agl::TextureData* tex5, agl::TextureData* nml1, agl::TextureData* nml2, agl::TextureData* nml3, agl::TextureData* nml4, agl::TextureData* nml5, s32, s32);

    agl::TextureData* getTexture4() const
    {
        return mTexture4;
    }

    void setTexture4(agl::TextureData* tex)
    {
        mTexture4 = tex;
    }

    agl::TextureData* getTexture5() const
    {
        return mTexture5;
    }
    
    void setTexture5(agl::TextureData* tex)
    {
        mTexture5 = tex;
    }

    agl::TextureData* getTexture1Normal() const
    {
        return mTexture1Normal;
    }
    
    void setTexture1Normal(agl::TextureData* tex)
    {
        mTexture1Normal = tex;
    }

    agl::TextureData* getTexture2Normal() const
    {
        return mTexture2Normal;
    }

    void setTexture2Normal(agl::TextureData* tex)
    {
        mTexture2Normal = tex;
    }

    agl::TextureData* getTexture3Normal() const
    {
        return mTexture3Normal;
    }

    void setTexture3Normal(agl::TextureData* tex)
    {
        mTexture3Normal = tex;
    }

    agl::TextureData* getTexture4Normal() const
    {
        return mTexture4Normal;
    }

    void setTexture4Normal(agl::TextureData* tex)
    {
        mTexture4Normal = tex;
    }

    agl::TextureData* getTexture5Normal() const
    {
        return mTexture5Normal;
    }

    void setTexture5Normal(agl::TextureData* tex)
    {
        mTexture5Normal = tex;
    }

    DecorationType getDecorationType() const
    {
        return mDecorationType;
    }

    void setDecorationType(DecorationType decoType)
    {
        mDecorationType = decoType;
    }

protected:
    u32 _9c;
    agl::TextureData* mTexture4;
    agl::TextureData* mTexture5;
    agl::TextureData* mTexture1Normal;
    agl::TextureData* mTexture2Normal;
    agl::TextureData* mTexture3Normal;
    agl::TextureData* mTexture4Normal;
    agl::TextureData* mTexture5Normal;
    DecorationType mDecorationType;
    u8 _BD[0xBBB];
};
static_assert(sizeof(TexQuadGrass) == 0xC78, "TexQuadGrass size mismatch");
