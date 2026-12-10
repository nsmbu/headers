#pragma once

#include <collision/BgUnitCode.h>
#include <graphics/TexQuadGrass.h>
#include <map/WaveType.h>
#include <utility/Direction.h>

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

/*
Bg::GrassFlower::GrassFlower()
Bg::prepare()
Bg::createBgCollisionBuffer_()
Bg::setupGrassAndFlower_()
Bg::calc()
Bg::updateWaveList()
Bg::updateBrosFloorList()
Bg::GrassFlowerCalc()
Bg::clearHitWind()
Bg::draw()
Bg::GrassFlower::draw()
Bg::getUnitNumber(unsigned short, unsigned short, unsigned char, bool)
Bg::getMaskedUnitNumber(unsigned short, unsigned short, unsigned char)
Bg::getUnitKind(unsigned short, unsigned short, unsigned char, bool) const

Bg::updateSandList()
Bg::setBrosFloor(sead::Vector2<float> const&, Bg::BrosFloorType)
Bg::getBgCollisionData_(unsigned short, unsigned short, unsigned char, bool) const
Bg::cvtUtCodeFromUnitNo_(unsigned short, bool) const
Bg::getUnitHitType2D(unsigned short, unsigned short, unsigned char) const
Bg::getUnitType2D(unsigned short, unsigned short, unsigned char) const
Bg::getUnitTypeInfo2D(unsigned short, unsigned short, unsigned char) const
Bg::getUnitTypeOption2D(unsigned short, unsigned short, unsigned char) const
Bg::getUnitAttr2D(unsigned short, unsigned short, unsigned char) const
Bg::getUnitSlipAttr2D(unsigned short, unsigned short, unsigned char) const
Bg::getUnitId(unsigned short, unsigned short, unsigned char, bool) const

Bg::setCoinGetBit_(unsigned short, unsigned short, int)
Bg::checkCoinGetFlagBit(unsigned short, unsigned short, int)
Bg::coinGetCommon_(unsigned short, unsigned short, int, unsigned short*, unsigned short*, unsigned short*)

Bg::setBubble(float, float, Bg::BubbleType, unsigned char, UniqueID)
Bg::registGrassUnit_(float, float, float, unsigned char, unsigned char, signed char)
Bg::registFlowerUnit_(float, float, float, unsigned char, unsigned char, signed char)
Bg::registButterflyUnit_(float, float, float, unsigned char, unsigned char, signed char)

Bg::checkHitWind(unsigned char, sead::Vector3<float>)

Bg::GrassFlower::~GrassFlower()
*/

class Bg
{
    // createInstance()                             Address: 0x02684EF0
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101DAB94
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0268B998
    // SingletonDisposer_::sStaticDisposer          Address: 0x101DAB98
    // SingletonDisposer_::vtbl                     Address: 0x100E4FF0
    SEAD_SINGLETON_DISPOSER(Bg)

public:
    struct DecorationInfo
    {
        sead::Vector3f pos;
        union
        {
            struct
            {
                u8 _c;
                u8 _d;
                u8 _e;
            } grass_settings;

            struct
            {
                u8 color;
                u8 index;
                u8 _e;
            } flower_settings;

            struct
            {
                u8 _c;
                u8 index;
                u8 _e;
            } butterfly_settings;
        };
    };

    enum HitWindType
    {
        cHitWindType_Invalid   = 0,
        cHitWindType_1         = 1,
        cHitWindType_2         = 2,
        cHitWindType_Spin      = 3,
        cHitWindType_Run       = 4
    };

    struct HitWind
    {
        sead::Vector3f pos;
        f32 radius;
        u8 _11;
        s8 direction;
    };
    static_assert(sizeof(HitWind) == 0x14, "Bg::HitWind size mismatch");

    class GrassFlower
    {
    public:
        struct Settings 
        {
            u8 _0[12];
            f32 _c;
            u8 _10[24];
            u32 _28;
            u32 _2c;
            u16 _30;
            bool _32;
            bool _33;
            bool _34;
            bool _35;
            bool _36;
            bool has_butterflies;
            u8 _38[60];
            bool has_big_flowers;
            u8 _75[3];
            u32 _78;
        };

    public:
        // Address: 0x0268A038
        void create();

        // Address: 0x02686428
        void execute(bool init);

        TexQuadGrass& getFlowerRenderer()
        {
            return mFlowerRenderer;
        }

        TexQuadGrass& getFlowerStalkRenderer()
        {
            return mFlowerStalkRenderer;
        }

        TexQuadGrass& getGrassRenderer()
        {
            return mGrassRenderer;
        }

        TexQuadGrass& getButterflyRenderer()
        {
            return mButterflyRenderer;
        }

        const nw::g3d::ResFile* getResFile() const
        {
            return mResFile;
        }

        nw::g3d::ResFile*& getResFile()
        {
            return mResFile;
        }

        agl::TextureData& getFlowerTexture(u32 index)
        {
            return mFlowerTextures[index];
        }

        agl::TextureData& getFlowerStalkTexture()
        {
            return mFlowerStalkTexture;
        }

        agl::TextureData& getButterflyTexture()
        {
            return mButterflyTexture;
        }

        agl::TextureData& getFlowerTextureNormal()
        {
            return mFlowerTextureNormal;
        }

        agl::TextureData& getFlowerStalkTextureNormal()
        {
            return mFlowerStalkTextureNormal;
        }

        agl::TextureData& getGrassTextureNormal(u32 index)
        {
            return mGrassTextureNormals[index];
        }

        agl::TextureData& getGrassTexture(u32 index)
        {
            return mGrassTextures[index];
        }

        Settings& getSettings()
        {
            return mSettings;
        }

    protected:
        TexQuadGrass mFlowerRenderer;
        TexQuadGrass mFlowerStalkRenderer;
        TexQuadGrass mGrassRenderer;
        TexQuadGrass mButterflyRenderer;
        nw::g3d::res::ResFile* mResFile;
        agl::TextureData mFlowerTextures[5];    // The values of the first two are copied into the last two
        agl::TextureData mFlowerStalkTexture;
        agl::TextureData mButterflyTexture;
        agl::TextureData mFlowerTextureNormal;
        agl::TextureData mFlowerStalkTextureNormal;
        agl::TextureData mGrassTextureNormals[5];
        agl::TextureData _3a6c;
        agl::TextureData mGrassTextures[5];
        Settings mSettings;
    };
    static_assert(sizeof(GrassFlower) == 0x3E90, "Bg::GrassFlower size mismatch");

public:
    // Address: 0x02684480
    Bg();
    // Address: 0x0268BB9C
    virtual ~Bg();

    // Address: 0x02684F74
    static u16* getUnitPointer_(u16 x, u16 y, u8 file, u8 layer, s32* block_idx = nullptr);
    // Address: 0x02685000
    static u16* getUnitPointer_(u16 x, u16 y, u8 layer, s32* block_idx = nullptr);

    // Address: 0x026850F0
    BgUnitCode getBgCheckData(u16 x, u16 y, u8 layer, bool with_p_sw = true); //! idk
    BgUnitCode getBgCheckData(f32 x, f32 y, u8 layer, bool with_p_sw = true)
    {
        return getBgCheckData(u16(x), u16(-y), layer, with_p_sw);
    }

    UtHitType getUnitHitType(u16 x, u16 y, u8 layer);
    UtHitType getUnitHitType(f32 x, f32 y, u8 layer)
    {
        return getUnitHitType(u16(x), u16(-y), layer);
    }

    UtType getUnitType(u16 x, u16 y, u8 layer);
    UtType getUnitType(f32 x, f32 y, u8 layer)
    {
        return getUnitType(u16(x), u16(-y), layer);
    }

    UtTypeInfo getUnitTypeInfo(u16 x, u16 y, u8 layer);
    UtTypeInfo getUnitTypeInfo(f32 x, f32 y, u8 layer)
    {
        return getUnitTypeInfo(u16(x), u16(-y), layer);
    }

    // Address: 0x02685378
    void bgUnitChange(u16 x, u16 y, u8 file, s32 layer, UtId unit_id);
    // Address: 0x026854A8
    void bgUnitChange(u16 x, u16 y, s32 layer, UtId unit_id);

    // Address: 0x0268B71C
    void setWaterWave(const sead::Vector2f& pos, WaveType type);

    // Address: 0x0268B8E4
    u8 MoveIndexGetAndInc();
    // Address: 0x0268B908
    void MoveIndexDeleteReserve(s32 index);

    // Address: 0x0268B964
    void registGrass(f32 x, f32 y, f32 z, u8, u8 index, s8);

    // Address: 0x0268B96C
    void registFlower(f32 x, f32 y, f32 z, u8 color, u8 index, s8);

    // Address: 0x02685914
    void registButterfly(f32 x, f32 y, f32 z, u8, u8 index, s8);

    // Address: 0x0268B974
    void setMoveUnitPos(u8 index, f32 x, f32 y, u8);

    // TODO: Symbols declare the vectors as passed by value, check ABI

    /**
     * @param type See @c HitWindType
     * @par Address: 0x02686080
     */
    void setHitWind(u8 type, const sead::Vector3f& pos, s32, s8 direction);

    /**
     * @brief Checks for gusts of wind caused by players affecting grass/flowers.
     * @param u8 See @c HitWindType
     * @return @c 0 for nothing, otherwise @c -1 or @c 1 for left and right respectively.
     * @par Address: 0x02685FB0
     */
    s8 checkHitWindAllDist(u8 type, const sead::Vector3f& pos, f32* dist);

    // Address: 0x0268B674
    void GrassFlowerCreate();

    // Address: Deleted
    void genMessage(sead::hostio::Context*);

    f32 getWaveSurfaceX(s32 index) const
    {
        return mWaveSurfaceX[index];
    }

    f32 getWaveSurfaceY(s32 index) const
    {
        return mWaveSurfaceY[index];
    }

    DecorationInfo& getGrassDecorationInfo(u32 index)
    {
        return mGrassDecorationInfo[index];
    }

    DecorationInfo& getFlowerDecorationInfo(u32 index)
    {
        return mFlowerDecorationInfo[index];
    }

    DecorationInfo& getButterflyDecorationInfo(u32 index)
    {
        return mButterflyDecorationInfo[index];
    }

    u32 getFlowerCount() const
    {
        return mFlowerNo;
    }

    u8 getFlowerType() const
    {
        return mFlowerType;
    }

    void setFlowerType(u8 type)
    {
        mFlowerType = type;
    }

    GrassFlower& getGrassFlower()
    {
        return mGrassFlower;
    }

    bool getHasLavaWaves() const
    {
        return mHasLavaWaves;
    }

    void setHasLavaWaves(u8 has_waves)
    {
        mHasLavaWaves = has_waves;
    }

    bool getHasLiquid() const
    {
        return mHasLiquid;
    }

    void setHasLiquid(bool has_liquid)
    {
        mHasLiquid = has_liquid;
    }

protected:
    u32             _10;
    f32             _14;
    f32             _18;
    f32             mWaveSurfaceX[1280];
    f32             mWaveSurfaceY[1280];
    bool            mHasLavaWaves;
    bool            mHasLiquid;
    u32             _2820;
    u8              _2824[0x558];
    u8              _2d7c[0x558];
    u8              _32d4[0x88];
    u8              _335c[800];
    u8              _367c[100];
    u8              _36e0[100];
    u32             _3744[100];
    DecorationInfo* mGrassDecorationInfo;
    DecorationInfo* mFlowerDecorationInfo;
    DecorationInfo* mButterflyDecorationInfo;
    u32             mFlowerNo;
    HitWind         mHitWind[40];
    sead::Vector2f  mFlowerPositions[100];
    u8              _3f24[100];
    u32             _3f88;
    u8              mFlowerType;
    bool            mHasFlowers;
    GrassFlower     mGrassFlower;
    u8              _7e20[0x1D64];
};
static_assert(sizeof(Bg) == 0x9B88, "Bg size mismatch");
