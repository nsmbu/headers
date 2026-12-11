#pragma once

#include <common/aglResShaderArchive.h>
#include <common/aglShaderProgramArchive.h>

// TODO: convert to class and complete everything else
/*
ModelShaderArchive::ModelShaderArchive()
ModelShaderArchive::ModelShaderArchive()
ModelShaderArchive::~ModelShaderArchive()
ModelShaderArchive::~ModelShaderArchive()
ModelShaderArchive::~ModelShaderArchive()
ModelShaderArchive::setBinary(void*)
ModelShaderArchive::setup(sead::Heap*, sead::Heap*)
ModelShaderArchive::initialize(void*, sead::Heap*, sead::Heap*)
ModelShaderArchive::getModelShader(int) const
ModelShaderArchive::searchModelShader(sead::SafeStringBase<char> const&) const
ModelShaderArchive::searchModelShader(nn::g3d::ResModel const*, nn::g3d::ResMaterial const*) const
ModelShaderArchive::genMessage(sead::hostio::Context*)
ModelShaderArchive::listenPropertyEvent(sead::hostio::PropertyEvent const*)
*/

struct ModelShaderArchive
{
    agl::ShaderProgramArchive*              obj;
    const agl::ResBinaryShaderArchiveData*  res_binary_archive;
    const agl::ResShaderArchiveData*        res_archive;
    bool                                    initialized;
};
static_assert(sizeof(ModelShaderArchive) == 0x10, "ModelShaderArchive size mismatch");
