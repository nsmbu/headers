#pragma once

#include <graphics/ModelShaderArchive.h>

#include <container/seadBuffer.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include <resource/seadArchiveRes.h>

#include <nw/g3d/res/g3d_ResFile.h>

/*
ModelRes::IModelResourceCallback::ResFileCallbackArg

ModelRes::setUpImpl_(sead::ArchiveRes*, sead::SafeStringBase<char> const&, nn::g3d::ResFile*, sead::Heap*, sead::ArchiveRes*)
ModelRes::setUp(sead::ArchiveRes*, sead::SafeStringBase<char> const&, sead::Heap*, sead::ArchiveRes*)
ModelRes::setUpEx(sead::ArchiveRes*, sead::SafeStringBase<char> const&, nn::g3d::ResFile*, sead::Heap*, sead::ArchiveRes*)

ModelRes::setUpShaders(sead::ArchiveRes*, sead::Heap*)
ModelRes::getTexturePatternAnmIndex(sead::SafeStringBase<char> const&) const
ModelRes::getShaderParamAnmIndex(sead::SafeStringBase<char> const&) const
ModelRes::getColorAnmIndex(sead::SafeStringBase<char> const&) const
ModelRes::getTexSrtAnmIndex(sead::SafeStringBase<char> const&) const
ModelRes::isValid() const
ModelRes::searchModelShader(nn::g3d::ResModel const*, ResMaterialEx const*) const
ModelRes::getResFileSize() const
ModelRes::bakeSkeletalAnm(int, sead::Heap*)
ModelRes::bakeAllSkeletalAnm(sead::Heap*)

? I think this is getModelShaderProgramArchive equivalent for Ounce
ModelRes::getResModelEx(int)
ModelRes::getResModelEx(int) const

ModelRes::getResSkeletalAnmEx(int)
ModelRes::getResSkeletalAnmEx(int) const
ModelRes::getResMaterialAnmEx(MaterialAnmType, int)
ModelRes::getResMaterialAnmEx(MaterialAnmType, int) const
ModelRes::searchResSkeletalAnmExIndex(sead::SafeStringBase<char> const&) const
ModelRes::searchResMaterialAnmExIndex(MaterialAnmType, sead::SafeStringBase<char> const&) const
ModelRes::updateShapeResourceDL()
ModelRes::appendOptimizeInfo(sead::BufferedSafeStringBase<char>*) const
ModelRes::countUpAnimationReferenceCounter()
ModelRes::countDownAnimationReferenceCounter()
ModelRes::getAnimationReferenceCounter() const
ModelRes::verifyReference() const

ModelRes::Stat::Stat()
ModelRes::Stat::Stat()
ModelRes::Stat::add(ModelRes::Stat const&)
ModelRes::Stat::genLabel(sead::hostio::Context*) const
ModelRes::calcStat(ModelRes::Stat*) const
ModelRes::genMessage(sead::hostio::Context*)
ModelRes::listenPropertyEvent(sead::hostio::PropertyEvent const*)
ModelRes::dumpReferenceInfo() const
*/

// vtbl Address: 0x100BD17C
class ModelRes : public sead::IDisposer
{
public:
    // Address: 0x024F5548
    ModelRes();
    // Address: 0x024F5684
    ~ModelRes() override;

    // Address: 0x024F55D0
    void destroy();

    // Address: 0x024F5C14
    void setUp(const sead::SafeString& filename, sead::Heap* heap);

    // Address: 0x024F56F8
    void setUpBinImpl_(
        sead::ArchiveRes* archive, const sead::SafeString& filename,
        const nw::g3d::res::ResFile* tex_res_file, sead::Heap* heap
    );

    // Address: 0x024F5C78
    void setUpBin(
        sead::ArchiveRes* archive, const sead::SafeString& filename,
        const nw::g3d::res::ResFile* tex_res_file, sead::Heap* heap
    );

    // Address: 0x024F5C7C
    agl::ShaderProgramArchive* getModelShaderProgramArchive(s32 idx_model) const;

    nw::g3d::res::ResFile* getResFile() const
    {
        return mResFile;
    }

protected:
    nw::g3d::res::ResFile*              mResFile;
    sead::Buffer<ModelShaderArchive>    mModelShaderArchive;
    u32                                 _1c;
};
static_assert(sizeof(ModelRes) == 0x20, "ModelRes size mismatch");
