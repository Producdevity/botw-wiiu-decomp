#include "botw/abi.h"
#include "botw/globals.h"
#include "gfx/seadGraphicsContext.h"

namespace sead {

namespace {

constexpr u32 kSetDepthStencilControl = 0x040047c8u;
constexpr u32 kSetStencilMask = 0x040048a0u;
constexpr u32 kSetPolygonControl = 0x04004870u;
constexpr u32 kSetPolygonOffset = 0x04004878u;
constexpr u32 kSetColorControl = 0x04004770u;
constexpr u32 kSetBlendControl = 0x04004750u;
constexpr u32 kSetBlendConstantColor = 0x04004740u;
constexpr u32 kSetAlphaTest = 0x04004728u;
constexpr u32 kSetTargetChannelMasks = 0x040048e8u;
constexpr u32 kSetAlphaToMask = 0x04004730u;
constexpr u32 kSetRasterizerClipControl = 0x04004880u;

} // namespace

GraphicsContext* GraphicsContext::construct(GraphicsContext* storage) {
    if (!storage)
        storage = botw::abi::call<GraphicsContext*>(0x0308e578u,
                                                    static_cast<u32>(sizeof(GraphicsContext)));
    if (!storage)
        return nullptr;

    storage->mBlendColor = {0.0f, 0.0f, 0.0f, 1.0f};
    storage->mDepthStencilControl = 0x36;
    for (auto& mask : storage->mStencilMask)
        mask = 0xffff00;
    storage->mPolygonControl = 0x280242;
    for (auto& offset : storage->mPolygonOffset)
        offset = 0.0f;
    storage->mColorControl = 0xcc0100;
    u32 target = 0;
    for (auto& blend : storage->mBlendControl)
        blend = {target++, 0x25040504};
    storage->mAlphaTest[1] = 0;
    storage->mAlphaTest[0] = 4;
    storage->mTargetChannelMasks = 0xffffffffu;
#if BOTW_GUEST_LAYOUT
    storage->mBlendColor = botw::global_at<Color4f, 0x1054a51cu>();
#endif
    storage->mBlendConstantColor = storage->mBlendColor;
    storage->mDepthClipEnabled = 0;
    return storage;
}

void GraphicsContext::apply(DrawContext* context) const {
    applyDepthStencilTest(context);
    applyPolygonControl(context);
    applyBlend(context);
    botw::abi::call<void>(kSetBlendConstantColor, &mBlendConstantColor);
    applyAlphaTest(context);
    applyColorMask(context);
    botw::GuestLocal<be<u32>> alpha_to_mask(0u);
    botw::abi::call<void>(kSetAlphaToMask, alpha_to_mask.ptr());
    botw::abi::call<void>(kSetRasterizerClipControl, 1u, mDepthClipEnabled ^ 1u);
}

void GraphicsContext::applyAlphaTest(DrawContext*) const {
    botw::abi::tail_call<void>(kSetAlphaTest, &mAlphaTest);
}

void GraphicsContext::applyDepthStencilTest(DrawContext*) const {
    botw::abi::call<void>(kSetDepthStencilControl, &mDepthStencilControl);
    botw::abi::call<void>(kSetStencilMask, &mStencilMask);
}

void GraphicsContext::applyColorMask(DrawContext*) const {
    botw::abi::tail_call<void>(kSetTargetChannelMasks, &mTargetChannelMasks);
}

void GraphicsContext::applyBlend(DrawContext*) const {
    botw::abi::call<void>(kSetColorControl, &mColorControl);
    for (const auto& blend : mBlendControl)
        botw::abi::call<void>(kSetBlendControl, &blend);
}

void GraphicsContext::applyPolygonControl(DrawContext*) const {
    botw::abi::call<void>(kSetPolygonControl, &mPolygonControl);
    botw::abi::call<void>(kSetPolygonOffset, &mPolygonOffset);
}

BOTW_EXPORT(0x030c0928, &GraphicsContext::construct);
BOTW_EXPORT(0x030c0a80, &GraphicsContext::apply);
BOTW_EXPORT(0x030c0b3c, &GraphicsContext::applyAlphaTest);
BOTW_EXPORT(0x030c0b44, &GraphicsContext::applyDepthStencilTest);
BOTW_EXPORT(0x030c0b7c, &GraphicsContext::applyColorMask);
BOTW_EXPORT(0x030c0b84, &GraphicsContext::applyBlend);
BOTW_EXPORT(0x030c0be0, &GraphicsContext::applyPolygonControl);

} // namespace sead
