// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "math/seadBoundBox.h"

namespace sead {

class Camera;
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
