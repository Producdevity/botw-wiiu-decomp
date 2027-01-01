#pragma once

#include "gfx/seadColor.h"

namespace sead {

class DrawContext;

class GraphicsContext {
  public:
    static GraphicsContext* construct(GraphicsContext* storage);
    void apply(DrawContext* context) const;
    void applyAlphaTest(DrawContext*) const;
    void applyDepthStencilTest(DrawContext*) const;
    void applyColorMask(DrawContext*) const;
    void applyBlend(DrawContext*) const;
    void applyPolygonControl(DrawContext*) const;

    struct BlendControl {
        be<u32> target;
        be<u32> control;
    };

    be<u32> mPolygonControl;
    be<u32> mDepthStencilControl;
    be<u32> mStencilMask[2];
    be<u32> mAlphaTest[2];
    be<u32> mColorControl;
    BlendControl mBlendControl[8];
    Color4f mBlendConstantColor;
    be<u32> mTargetChannelMasks;
    be<f32> mPolygonOffset[5];
    Color4f mBlendColor;
    u8 mDepthClipEnabled;
};

BOTW_CHECK_SIZE(GraphicsContext, 0x98);
BOTW_CHECK_OFFSET(GraphicsContext, mDepthStencilControl, 0x04);
BOTW_CHECK_OFFSET(GraphicsContext, mStencilMask, 0x08);
BOTW_CHECK_OFFSET(GraphicsContext, mAlphaTest, 0x10);
BOTW_CHECK_OFFSET(GraphicsContext, mColorControl, 0x18);
BOTW_CHECK_OFFSET(GraphicsContext, mBlendControl, 0x1c);
BOTW_CHECK_OFFSET(GraphicsContext, mBlendConstantColor, 0x5c);
BOTW_CHECK_OFFSET(GraphicsContext, mTargetChannelMasks, 0x6c);
BOTW_CHECK_OFFSET(GraphicsContext, mPolygonOffset, 0x70);
BOTW_CHECK_OFFSET(GraphicsContext, mBlendColor, 0x84);
BOTW_CHECK_OFFSET(GraphicsContext, mDepthClipEnabled, 0x94);

} // namespace sead
