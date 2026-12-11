#pragma once

#include <basis/seadTypes.h>

enum UtHitType
{
    cUtHitType_None           = 0,    ///< Collision is not solid
    cUtHitType_Full           = 1,    ///< Collision is completely solid                        (filled)
    cUtHitType_Half           = 2,    ///< Collision is solid on the outer surface              (line)
    cUtHitType_HalfCeiling    = 3,    ///< Collision is solid on the inner surface              (line)
    cUtHitType_HalfBoth       = 4     ///< Collision is solid on the outer and inner surfaces   (line, TODO: verify that this is valid)
};

enum UtAttr
{
    cUtAttr_None       = 0,
    cUtAttr_Ice        = 1,
    cUtAttr_Snow       = 2,
    cUtAttr_Numa       = 3,
    cUtAttr_Sand       = 4,
    cUtAttr_Grass      = 5,
    cUtAttr_Cloud      = 6,
    cUtAttr_BeachSand  = 7,    ///< Unused.
    cUtAttr_Manta      = 8,    ///< Unused.
    cUtAttr_PalmTree   = 9,
    cUtAttr_Wood       = 10,
    cUtAttr_Water      = 11,
    cUtAttr_Carpet     = 12    ///< Now used for Beanstalk Leaf
};

enum UtSlipAttr
{
    cUtSlipAttr_Normal          = 0,    // Player can slide while colliding when crouching
    cUtSlipAttr_Slip            = 1,    // Player instantly enters sliding state when colliding
    cUtSlipAttr_NoSuberu        = 2,    // Player cannot slide while colliding
    cUtSlipAttr_IceLowSlip,
    cUtSlipAttr_SakaLowPow,
    cUtSlipAttr_SlipFlatAngle,
    cUtSlipAttr_SlideSlope,
    cUtSlipAttr_Num
};

enum UtType
{
    // ---------- Common ---------- //

    cUtType_None                  = 0,
    cUtType_SenLift               = 1,
    cUtType_WakuCoin              = 2,
    cUtType_Coin                  = 3,
    cUtType_ClearCoin             = 4,
    cUtType_Block                 = 5,
    cUtType_BreakBlock            = 6,
    cUtType_Q_Block               = 7,
    cUtType_TensenBlock           = 8,
    cUtType_QuarterBlock          = 9,
    cUtType_Clear_Q_Block         = 10,
    cUtType_Saka                  = 11,
    cUtType_Tenjou                = 12,
    cUtType_Water                 = 13,
    cUtType_Vine                  = 14,   // Vine, Fence and Climbable wall with ledge
    cUtType_Damage                = 15,
    cUtType_Dokan                 = 16,
    cUtType_BeltConveyor          = 17,
    cUtType_Chikuwa               = 18,
    cUtType_CaveEnter             = 19,
    cUtType_Kani                  = 20,
    cUtType_Hold                  = 21,
    cUtType_Pole                  = 22,

    // ------ Game--specific ------ //

    cUtType_PoleRope              = 23,   // Swinging chain/vine and Rope ladder
    cUtType_BreakIce              = 24,
    cUtType_MouseHole             = 25,
    cUtType_WaterStream           = 26,
    cUtType_Manta                 = 27,
    cUtType_PalmTree              = 28,
    cUtType_WoodBarrel            = 29,
    cUtType_TrplnCloud            = 30,
    cUtType_DrcBlock              = 31,
    cUtType_AirshipHand           = 32,
    cUtType_WaterGeyser           = 33,
    cUtType_BigBreakBlock         = 34,
    cUtType_Big_Q_Block           = 35,
    cUtType_BigBlock              = 36,
    cUtType_RemoconBalanceRideOff = 37,
    cUtType_LineTrain             = 38,
    cUtType_Unira                 = 39
};

enum UtTypeInfo
{
    cUtTypeInfo_None,
    cUtTypeInfo_VineStop,
    cUtTypeInfo_Num
};

enum UtTypeOpt
{
    cTypeOpt_None
};

enum UtTypeInfo_WakuCoin
{
    cUtTypeInfo_WakuCoin_Normal,
    TypeInfo_WakuCoin_Multi,
    cUtTypeInfo_WakuCoin_Num
};

enum UtTypeInfo_Coin
{
    cUtTypeInfo_Coin_Yellow,
    cUtTypeInfo_Coin_Red,
    cUtTypeInfo_Coin_Blue,
    cUtTypeInfo_CoinNum
};

enum UtTypeInfo_ClearCoin
{
    cUtTypeInfo_ClearCoin_Blue,
    cUtTypeInfo_ClearCoin_Num,
};

enum UtTypeInfo_Block
{
    cUtTypeInfo_Block_Brown,
    cUtTypeInfo_Block_Stone,
    cUtTypeInfo_Block_Wood,
    cUtTypeInfo_Block_Red,
    cUtTypeInfo_Block_Num
};

enum UtTypeInfo_TensenBlock
{
    cUtTypeInfo_TensenBlock_0,
    cUtTypeInfo_TensenBlock_1,
    cUtTypeInfo_TensenBlock_Num
};

enum UtTypeInfo_Saka
{
    cUtTypeInfo_Saka_00,
    cUtTypeInfo_Saka_01,
    cUtTypeInfo_Saka_02,
    cUtTypeInfo_Saka_03,
    cUtTypeInfo_Saka_04,
    cUtTypeInfo_Saka_05,
    cUtTypeInfo_Saka_06,
    cUtTypeInfo_Saka_07,
    cUtTypeInfo_Saka_08,
    cUtTypeInfo_Saka_09,
    cUtTypeInfo_Saka_0A,
    cUtTypeInfo_Saka_0B,
    cUtTypeInfo_Saka_0C,
    cUtTypeInfo_Saka_0D,
    cUtTypeInfo_Saka_0E,
    cUtTypeInfo_Saka_0F,
    cUtTypeInfo_Saka_10,
    cUtTypeInfo_Saka_11,
    cUtTypeInfo_Saka_12,
    cUtTypeInfo_Saka_Num
};

enum UtTypeInfo_Tenjou
{
    cUtTypeInfo_Tenjou_00,
    cUtTypeInfo_Tenjou_01,
    cUtTypeInfo_Tenjou_02,
    cUtTypeInfo_Tenjou_03,
    cUtTypeInfo_Tenjou_04,
    cUtTypeInfo_Tenjou_05,
    cUtTypeInfo_Tenjou_06,
    cUtTypeInfo_Tenjou_07,
    cUtTypeInfo_Tenjou_08,
    cUtTypeInfo_Tenjou_09,
    cUtTypeInfo_Tenjou_0A,
    cUtTypeInfo_Tenjou_0B,
    cUtTypeInfo_Tenjou_0C,
    cUtTypeInfo_Tenjou_0D,
    cUtTypeInfo_Tenjou_0E,
    cUtTypeInfo_Tenjou_0F,
    cUtTypeInfo_Tenjou_10,
    cUtTypeInfo_Tenjou_11,
    cUtTypeInfo_Tenjou_12,
    cUtTypeInfo_Tenjou_Num
};

enum UtTypeInfo_Water
{
    cUtTypeInfo_Water_Normal,
    cUtTypeInfo_Water_Air,
    cUtTypeInfo_Water_Lava,
    cUtTypeInfo_Water_Doku,
    cUtTypeInfo_Water_Numa,
    cUtTypeInfo_Water_Num
};

enum UtTypeInfo_Damage
{
    cUtTypeInfo_Damage_Turara00,
    cUtTypeInfo_Damage_Turara10,
    cUtTypeInfo_Damage_Turara11,
    cUtTypeInfo_Damage_Left,
    cUtTypeInfo_Damage_Right,
    cUtTypeInfo_Damage_Top,
    cUtTypeInfo_Damage_Bottom,
    cUtTypeInfo_Damage_Die,
    cUtTypeInfo_Damage_Lava,
    cUtTypeInfo_Damage_Doku,
    cUtTypeInfo_Damage_Num
};

enum UtTypeInfo_Dokan
{
    cUtTypeInfo_Dokan_0,          // Vert. Top Entrance Left
    cUtTypeInfo_Dokan_1,          // Vert. Top Entrance Right
    cUtTypeInfo_Dokan_2,          // Vert. Bottom Entrance Left
    cUtTypeInfo_Dokan_3,          // Vert. Bottom Entrance Right
    cUtTypeInfo_Dokan_4,          // Horiz. Left Entrance Top
    cUtTypeInfo_Dokan_5,          // Horiz. Left Entrance Bottom
    cUtTypeInfo_Dokan_6,          // Horiz. Right Entrance Top
    cUtTypeInfo_Dokan_7,          // Horiz. Right Entrance Bottom
    cUtTypeInfo_Dokan_Mame0,      // Vert. Mini Pipe Top
    cUtTypeInfo_Dokan_Mame1,      // Vert. Mini Pipe Bottom
    cUtTypeInfo_Dokan_Mame2,      // Horiz. Mini Pipe Left
    cUtTypeInfo_Dokan_Mame3,      // Horiz. Mini Pipe Right
    cUtTypeInfo_Dokan_Pipe0,      // Vert. Center Left
    cUtTypeInfo_Dokan_Pipe1,      // Vert. Center Right
    cUtTypeInfo_Dokan_Pipe2,      // Vert. Intersection Left
    cUtTypeInfo_Dokan_Pipe3,      // Vert. Intersection Right
    cUtTypeInfo_Dokan_Pipe4,      // Horiz. Center Top
    cUtTypeInfo_Dokan_Pipe5,      // Horiz. Center Bottom
    cUtTypeInfo_Dokan_Pipe6,      // Horiz. Intersection Top
    cUtTypeInfo_Dokan_Pipe7,      // Horiz. Intersection Bottom
    cUtTypeInfo_Dokan_Pipe8,
    cUtTypeInfo_Dokan_Pipe9,
    cUtTypeInfo_Dokan_PipeB,
    cUtTypeInfo_Dokan_MamePipe0,  // Vert. Mini Pipe Center
    cUtTypeInfo_Dokan_MamePipe1,  // Horiz. Mini Pipe Center
    cUtTypeInfo_Dokan_Break0,
    cUtTypeInfo_Dokan_Break1,
    cUtTypeInfo_Dokan_Break2,
    cUtTypeInfo_Dokan_Break3,
    cUtTypeInfo_Dokan_Break4,
    cUtTypeInfo_Dokan_Break5,
    cUtTypeInfo_Dokan_Break6,
    cUtTypeInfo_Dokan_Break7,
    cUtTypeInfo_Dokan_MameBreak0,
    cUtTypeInfo_Dokan_MameBreak1,
    cUtTypeInfo_Dokan_Tunagi,     // Pipe Joint
    cUtTypeInfo_Dokan_MamePipe2,  // Vert. Mini Pipe Intersection
    cUtTypeInfo_Dokan_MamePipe3,  // Horiz. Mini Pipe Intersection
    cUtTypeInfo_Dokan_Num
};

enum UtTypeInfo_Chikuwa
{
    cUtTypeInfo_Chikuwa_Normal,
    cUtTypeInfo_Chikuwa_Num
};

enum UtTypeInfo_BeltConveyor
{
    cUtTypeInfo_BeltConveyor_Left,
    cUtTypeInfo_BeltConveyor_Right,
    cUtTypeInfo_BeltConveyor_Left_High,
    cUtTypeInfo_BeltConveyor_Right_High,
    cUtTypeInfo_BeltConveyor_Num
};

enum UtTypeInfo_SenLift
{
    // TODO
    cUtTypeInfo_SenLift_Yoko = 4,
    cUtTypeInfo_SenLift_Tate,
    cUtTypeInfo_SenLift_Nuki = 32,
    cUtTypeInfo_SenLift_Num
};

enum UtTypeInfo_Vine
{
    cUtTypeInfo_Vine_Ivy,
    cUtTypeInfo_Vine_Rock,
    cUtTypeInfo_Vine_Wire,
    cUtTypeInfo_Vine_Num
};

enum UtTypeOpt_DokanColor
{
    cUtTypeOpt_DokanColor_Green,
    cUtTypeOpt_DokanColor_Red,
    cUtTypeOpt_DokanColor_Yellow,
    cUtTypeOpt_DokanColor_Blue,
    cUtTypeOpt_DokanColor_Num
};

enum UtId
{
    cUtId_Invalid = -1,
    cUtId_Null = 0,

    cUtId_InvBlockSolid,
    cUtId_InvVineStopper,
    cUtId_InvBlockCoin,
    cUtId_InvBlockFireFlower,
    cUtId_InvBlockStar,
    cUtId_InvBlock1UP,
    cUtId_InvBlockVine,
    cUtId_InvBlockMiniMushroom,
    cUtId_InvBlockPropeller,
    cUtId_InvBlockPenguin,
    cUtId_InvBlockSolidOnTop,
    cUtId_InvBlockSolidHalf,
    cUtId_InvBlockIceFlower,
    cUtId_InvClimbablePole,
    cUtId_InvRope, ///< Not functional?
    cUtId_InvBlockAcorn = 29,
    cUtId_InvMuncher = 45,

    cUtId_BrickBlockFireFlower = 16,
    cUtId_BrickBlockStar,
    cUtId_BrickBlock1UP,
    cUtId_BrickBlockVine,
    cUtId_BrickBlockMiniMushroom,
    cUtId_BrickBlockPropeller,
    cUtId_BrickBlockPenguin,
    cUtId_BrickBlockIceFlower,
    cUtId_BrickBlockAcorn,
    cUtId_BrickBlockYoshiEgg,
    cUtId_BrickBlockCoin,
    cUtId_BrickBlockCoin10,
    cUtId_BrickBlock = 48,

    cUtId_CoinDashMultiplayer = 28,
    cUtId_Coin = 30,
    cUtId_CoinDash,

    cUtId_QBlockFireFlower,
    cUtId_QBlockStar,
    cUtId_QBlockCoinStar,
    cUtId_QBlockVine,
    cUtId_QBlockMiniMushroom,
    cUtId_QBlockPropeller,
    cUtId_QBlockPenguin,
    cUtId_QBlockIceFlower,
    cUtId_QBlockAcorn,
    cUtId_QBlockYoshiEgg,
    cUtId_QBlockSpring,
    cUtId_QBlock = 49,

    cUtId_Bridge = 43,
    cUtId_MiniPassage,

    cUtId_BlueCoin = 46,
    cUtId_BlueCoin_CoreCoin,

    cUtId_BlockUsed = 50,
    cUtId_BlockWood,
    cUtId_BlockStone,
    cUtId_BlockBlue,
    cUtId_BlockDonutLift,
    cUtId_BlockRed = 208,

    cUtId_Fragment_BrickBlock_0 = 55,
    cUtId_Fragment_BrickBlock_1,
    cUtId_Fragment_BrickBlock_2,

    cUtId_Fragment_QBlock_0,
    cUtId_Fragment_QBlock_1,
    cUtId_Fragment_QBlock_2,

    cUtId_Fragment_BlockRed_0,
    cUtId_Fragment_BlockRed_1,
    cUtId_Fragment_BlockRed_2,

    cUtId_Fragment_BlockUsed_0 = 71,
    cUtId_Fragment_BlockUsed_1,
    cUtId_Fragment_BlockUsed_2,

    cUtId_Fragment_BlockWood_0,
    cUtId_Fragment_BlockWood_1,
    cUtId_Fragment_BlockWood_2,

    cUtId_Fragment_BlockStone_0,
    cUtId_Fragment_BlockStone_1,
    cUtId_Fragment_BlockStone_2,

    // ...

    cUtId_ConveyorRight_0 = 144,
    cUtId_ConveyorRight_1,
    cUtId_ConveyorRight_2,

    cUtId_ConveyorLeft_0,
    cUtId_ConveyorLeft_1,
    cUtId_ConveyorLeft_2,

    cUtId_ConveyorRightFast_0 = 160,
    cUtId_ConveyorRightFast_1,
    cUtId_ConveyorRightFast_2,

    cUtId_ConveyorLeftFast_0,
    cUtId_ConveyorLeftFast_1,
    cUtId_ConveyorLeftFast_2,

    // ...

    cUtId_Pa0_Unit_Num = 256,
    cUtId_Pa1_Unit_Num = 256 + cUtId_Pa0_Unit_Num,
    cUtId_Pa2_Unit_Num = 256 + cUtId_Pa1_Unit_Num,
    cUtId_Pa3_Unit_Num = 256 + cUtId_Pa2_Unit_Num
};

class BgUnitCode
{
public:
    static const u64 cPanelTypeMask         = 0x000000000000FFFF;
    static const u64 cPanelTypeInfoMask     = 0x0000000000FF0000;
    static const u64 cPanelTypeOptionMask   = 0x00000000FF000000;
    static const u64 cPanelHitTypeMask      = 0x0000000F00000000;
    static const u64 cPanelSlipAttrMask     = 0x000000F000000000;
    static const u64 cPanelAttrMask         = 0x0000FF0000000000;

    enum Shift
    {
        cShift_Type = 0,
        cShift_TypeInfo = 16,
        cShift_TypeOption = 24,
        cShift_HitType = 32,
        cShift_SlipAttr = 36,
        cShift_Attr = 40
    };

public:
    BgUnitCode()
        : mData(0)
    { }

    BgUnitCode(UtHitType hit_type, UtAttr attr, UtSlipAttr slip_attr, UtType type, UtTypeInfo type_info, UtTypeOpt type_option)
        : mData(0)
    {
        setHitType(hit_type);
        setAttr(attr);
        setSlipAttr(slip_attr);
        setType(type);
        setTypeInfo(type_info);
        setTypeOption(type_option);
    }

    UtType getType() const
    {
        return UtType((mData & cPanelTypeMask) >> cShift_Type);
    }

    void setType(UtType type)
    {
        mData &= ~cPanelTypeMask;
        mData |= (u64(type) << cShift_Type) & cPanelTypeMask;
    }

    UtTypeInfo getTypeInfo() const
    {
        return UtTypeInfo((mData & cPanelTypeInfoMask) >> cShift_TypeInfo);
    }

    void setTypeInfo(UtTypeInfo type_info)
    {
        mData &= ~cPanelTypeInfoMask;
        mData |= (u64(type_info) << cShift_TypeInfo) & cPanelTypeInfoMask;
    }

    UtTypeOpt getTypeOption() const
    {
        return UtTypeOpt((mData & cPanelTypeOptionMask) >> cShift_TypeOption);
    }

    void setTypeOption(UtTypeOpt type_option)
    {
        mData &= ~cPanelTypeOptionMask;
        mData |= (u64(type_option) << cShift_TypeOption) & cPanelTypeOptionMask;
    }

    UtHitType getHitType() const
    {
        return UtHitType((mData & cPanelHitTypeMask) >> cShift_HitType);
    }

    void setHitType(UtHitType hit_type)
    {
        mData &= ~cPanelHitTypeMask;
        mData |= (u64(hit_type) << cShift_HitType) & cPanelHitTypeMask;
    }

    UtSlipAttr getSlipAttr() const
    {
        return UtSlipAttr((mData & cPanelSlipAttrMask) >> cShift_SlipAttr);
    }

    void setSlipAttr(UtSlipAttr slip_attr)
    {
        mData &= ~cPanelSlipAttrMask;
        mData |= (u64(slip_attr) << cShift_SlipAttr) & cPanelSlipAttrMask;
    }

    UtAttr getAttr() const
    {
        return UtAttr((mData & cPanelAttrMask) >> cShift_Attr);
    }

    void setAttr(UtAttr attr)
    {
        mData &= ~cPanelAttrMask;
        mData |= (u64(attr) << cShift_Attr) & cPanelAttrMask;
    }

    operator u64() const
    {
        return mData;
    }

protected:
    u64 mData;
};
