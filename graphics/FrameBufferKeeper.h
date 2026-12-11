#pragma once

#include <prim/seadSafeString.h>

/*
FrameBufferKeeper::SingletonDisposer_::~SingletonDisposer_()
FrameBufferKeeper::createInstance(sead::Heap*)
FrameBufferKeeper::deleteInstance()
FrameBufferKeeper::FrameBufferKeeper()
FrameBufferKeeper::FrameBufferKeeper()
FrameBufferKeeper::initialize(sead::Heap*)
FrameBufferKeeper::setCaptureSrcArea(FrameBufferKeeper::BufferID, sead::BoundBox2<float> const&)
FrameBufferKeeper::allocAndCapture(FrameBufferKeeper::BufferID, agl::lyr::RenderInfo const&)
FrameBufferKeeper::allocAndCaptureImpl_(FrameBufferKeeper::BufferID, agl::lyr::RenderInfo const&, bool)
FrameBufferKeeper::allocAndCaptureForceDisableGaussian(FrameBufferKeeper::BufferID, agl::lyr::RenderInfo const&)
FrameBufferKeeper::changeWidthHeight_(FrameBufferKeeper::BufferID)
FrameBufferKeeper::free(FrameBufferKeeper::BufferID)
FrameBufferKeeper::genMessage(sead::hostio::Context*)
FrameBufferKeeper::listenPropertyEvent(sead::hostio::PropertyEvent const*)

FrameBufferKeeperUtil::drawCapturedTexture(FrameBufferKeeper::BufferID, agl::lyr::RenderInfo const&)
*/

class Model;

class FrameBufferKeeperUtil
{
public:
    /**
     * @param frame_buffer_index Is always ignored and it gets frame buffer 2. Was actually removed in Ounce.
     * @par Address: 0x024DEA14
     */
    static void replaceDummyTexture(Model* model, s32 frame_buffer_index, const sead::SafeString& texture_name);
    // Address: 0x024DEA28
    static void adjustScreenTexCoord(Model* model, s32 material_index, s32 tex_mtx_index);
};
