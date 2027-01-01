// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "math/seadBoundBox.h"

namespace sead {

class Camera;
class DrawContext;
class Projection;
struct LogicalFrameBuffer {
    Vector2f mVirtualSize;
    BoundBox2f mPhysicalArea;
};
BOTW_CHECK_SIZE(LogicalFrameBuffer, 0x18);
BOTW_CHECK_OFFSET(LogicalFrameBuffer, mVirtualSize, 0x00);
BOTW_CHECK_OFFSET(LogicalFrameBuffer, mPhysicalArea, 0x08);
template <typename T> struct Ray {
    T mOrigin;
    T mDir;
};

class Viewport : public BoundBox2f {
  public:
    static constexpr u32 kProjUnprojectVec3 = 0x030c11acu;
    static constexpr u32 kProjUnprojectRay = 0x030c11f8u;

    static Viewport* construct(Viewport* storage);
    static Viewport* constructWithSize(Viewport* storage, f32 x, f32 y, f32 width, f32 height);
    void setToFrameBuffer(const LogicalFrameBuffer& fb);
    void apply(DrawContext* context, const LogicalFrameBuffer& fb) const;
    void applyViewport(DrawContext* context, const LogicalFrameBuffer& fb) const;
    void applyScissor(DrawContext* context, const LogicalFrameBuffer& fb) const;
    void getOnFrameBufferPos(Vector2f* dst, const LogicalFrameBuffer& fb) const;
    void getOnFrameBufferSize(Vector2f* dst, const LogicalFrameBuffer& fb) const;
    void project(Vector2f* out, const Vector3f& pos) const;
    void project(Vector2f* out, const Vector2f& pos) const;
    void unproject(Vector3f* out, const Vector2f& pos, const Projection& proj,
                   const Camera& cam) const;
    void unproject(Ray<Vector3f>* out, const Vector2f& pos, const Projection& proj,
                   const Camera& cam) const;

    be<s32> mDevicePosture;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_SIZE(Viewport, 0x18);

} // namespace sead
