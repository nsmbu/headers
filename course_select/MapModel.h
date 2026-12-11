#pragma once

#include <graphics/AnimModel.h>

/*
MapModel::~MapModel()
MapModel::~MapModel()
MapModel::initialize(WorldMgr::World, int)
MapModel::deleteAllDebugMaterial_()
MapModel::makeMaterialList_(AnimModelBase*)
MapModel::calc()
MapModelUtil::checkViewFrustumCulling(AnimModelBase*)
MapModel::calcWaterPillarSE_()
MapModel::createMapObj()
MapModel::entryW7Bridge_()
MapModel::checkExistMaterialName_(AnimModelBase*, sead::SafeStringBase<char> const&)
MapModel::entryMaterialName_(sead::SafeStringBase<char> const&)
MapModel::isExistMaterial(sead::SafeStringBase<char> const&) const
MapModel::setDrawAllDebugMaterial_(bool)
MapModel::createRouteAnim()
MapModel::createRouteModel_()
MapModel::createExRouteAnimation_()
MapModel::createRouteAnimation_()
MapModel::createMaskRouteAnim_(AnimModelBase*, sead::FixedSafeString<14> const&)
MapModel::checkExistMaskRouteAnim_(sead::SafeStringBase<char> const&) const
MapModel::createSkeletalRouteAnim_(AnimModelBase*, char const*, int)
MapModel::createSkeletalRouteAnim_(AnimModelBase*, sead::SafeStringBase<char> const&, int)
MapModel::createColorRouteAnim_(AnimModelBase*, char const*)
MapModel::createTexSrtRouteAnim_(AnimModelBase*, char const*)
MapModel::createTexSrtRouteAnim_(AnimModelBase*, sead::SafeStringBase<char> const&)
MapModel::createColorRouteAnim_(AnimModelBase*, sead::SafeStringBase<char> const&)
ColorRouteAnimation* MapModel::getRouteAnim<ColorRouteAnimation>(sead::SafeStringBase<char> const&)
TexSrtRouteAnimation* MapModel::getRouteAnim<TexSrtRouteAnimation>(sead::SafeStringBase<char> const&)
SkeletalRouteAnimation* MapModel::getRouteAnim<SkeletalRouteAnimation>(sead::SafeStringBase<char> const&)
MaskRouteAnimation* MapModel::getRouteAnim<MaskRouteAnimation>(sead::SafeStringBase<char> const&)
MapModel::makeMaterialNameByRouteName_(sead::FixedSafeString<14>&, sead::SafeStringBase<char> const&)
bool MapModel::setRouteAnim<ColorRouteAnimation>(sead::SafeStringBase<char> const&, bool)
bool MapModel::setRouteAnim<TexSrtRouteAnimation>(sead::SafeStringBase<char> const&, bool)
bool MapModel::setRouteAnim<SkeletalRouteAnimation>(sead::SafeStringBase<char> const&, bool)
bool MapModel::setRouteAnim<MaskRouteAnimation>(sead::SafeStringBase<char> const&, bool)
MapModel::getMaskRouteAnim_(sead::SafeStringBase<char> const&)
sead::FormatFixedSafeString<2>::FormatFixedSafeString(char const*, ...)
MapModel::getModelRes() const
MapModel::checkExistRouteModel_(sead::SafeStringBase<char> const&) const
MapModel::createRouteModelCore_(sead::SafeStringBase<char> const&)
ModelRes::getModelIndex(sead::SafeStringBase<char> const&) const
MapModel::checkExistRouteAnim_(sead::SafeStringBase<char> const&) const
MapModel::createRouteAnimationCore_(sead::SafeStringBase<char> const&)
MapModel::getRouteModelIndex_(sead::SafeStringBase<char> const&) const
MapModel::getTrapAnimColor_(sead::SafeStringBase<char> const&) const
MapModel::getTrapAnimSkeletal_(sead::SafeStringBase<char> const&) const
MapModel::getTrapAnimName_(RouteMgrInfo::TrapStts, sead::FixedSafeString<32>&) const
MapModel::bindTrapAnim(RouteMgrInfo::TrapStts, bool, float)
MapModel::isStopTrapAnim(RouteMgrInfo::TrapStts)
MapModel::createDecorateAnimModel()
MapModel::createDecorateAnimModelCore_(sead::SafeStringBase<char> const&)
MapModel::initTrapModel()
MapModel::setW8CloudBGDemoAnim(MapAnimModel::W8CloudAnimType, float, float)
MapModel::initWaterPillarSE()
MapModel::parallelExecute()
MapModelActorFactory::createActor(MapModel const&)
*/

class MapModel
{
public:
    // Address: 0x022961AC
    MapModel(const sead::SafeString&);
    
    // Address: 0x02297A24
    void draw();

    AnimModel* getModel() const
    {
        return mModel;
    }

    AnimModel* getModelWorld()
    {
        return mModelWorld;
    }

    const AnimModel* getModelWorld() const
    {
        return mModelWorld;
    }

    AnimModel* getModelTrap()
    {
        return mModelTrap;
    }

    const AnimModel* getModelTrap() const
    {
        return mModelTrap;
    }

protected:
    u8 _0[0x4 - 0x0];
    AnimModel* mModel;
    AnimModel* mModelWorld;
    AnimModel* mModelTrap;
    u8 _10[0x6E4 - 0x10];
    s32 mWorld;
    s32 mWorldSubLetter;
    u8 _6ec[0x700 - 0x6EC];
    sead::FixedSafeString<32> mName;
    sead::ListNode mNode;
};
static_assert(sizeof(MapModel) == 0x734, "MapModel size mismatch");
