// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "gfx/seadViewport.h"

#include "botw/abi.h"

namespace sead {

void Viewport::getOnFrameBufferSize(Vector2f* dst, const LogicalFrameBuffer& fb) const {
    f32 w = static_cast<f32>(mMax.x) - static_cast<f32>(mMin.x);
    f32 h = static_cast<f32>(mMax.y) - static_cast<f32>(mMin.y);
    dst->x = w;
    dst->y = h;
    const u32 posture = static_cast<u32>(static_cast<s32>(mDevicePosture));
    if (posture == 1u || posture == 2u) {
        dst->x = h;
        dst->y = w;
    }
    dst->x = static_cast<f32>(dst->x) / static_cast<f32>(fb.mVirtualSize.x);
    dst->y = static_cast<f32>(dst->y) / static_cast<f32>(fb.mVirtualSize.y);
    const f32 phys_w =
        static_cast<f32>(fb.mPhysicalArea.mMax.x) - static_cast<f32>(fb.mPhysicalArea.mMin.x);
    dst->x = static_cast<f32>(dst->x) * phys_w;
    const f32 phys_h =
        static_cast<f32>(fb.mPhysicalArea.mMax.y) - static_cast<f32>(fb.mPhysicalArea.mMin.y);
    dst->y = static_cast<f32>(dst->y) * phys_h;
}

void Viewport::project(Vector2f* out, const Vector3f& pos) const {
    out->x = getHalfSizeX() * static_cast<f32>(pos.x);
    out->y = getHalfSizeY() * static_cast<f32>(pos.y);
}

void Viewport::project(Vector2f* out, const Vector2f& pos) const {
    out->x = getHalfSizeX() * static_cast<f32>(pos.x);
    out->y = getHalfSizeY() * static_cast<f32>(pos.y);
}

void Viewport::unproject(Vector3f* out, const Vector2f& pos, const Projection& proj,
                         const Camera& cam) const {
    botw::GuestLocal<Vector3f> ndc;
    ndc->x = static_cast<f32>(pos.x) / getHalfSizeX();
    ndc->y = static_cast<f32>(pos.y) / getHalfSizeY();
    ndc->z = 0.0f;
    botw::abi::call<void>(kProjUnprojectVec3, &proj, out, ndc.ptr(), &cam);
}

void Viewport::unproject(Ray<Vector3f>* out, const Vector2f& pos, const Projection& proj,
                         const Camera& cam) const {
    botw::GuestLocal<Vector3f> ndc;
    ndc->x = static_cast<f32>(pos.x) / getHalfSizeX();
    ndc->y = static_cast<f32>(pos.y) / getHalfSizeY();
    ndc->z = 0.0f;
    botw::abi::call<void>(kProjUnprojectRay, &proj, out, ndc.ptr(), &cam);
}

BOTW_EXPORT(0x030c4448, &Viewport::getOnFrameBufferSize);
BOTW_EXPORT_OVERLOAD(0x030c463c, void (Viewport::*)(Vector2f*, const Vector3f&) const,
                     &Viewport::project);
BOTW_EXPORT_OVERLOAD(0x030c4680, void (Viewport::*)(Vector2f*, const Vector2f&) const,
                     &Viewport::project);
BOTW_EXPORT_OVERLOAD(0x030c46c4,
                     void (Viewport::*)(Vector3f*, const Vector2f&, const Projection&,
                                        const Camera&) const,
                     &Viewport::unproject);
BOTW_EXPORT_OVERLOAD(0x030c473c,
                     void (Viewport::*)(Ray<Vector3f>*, const Vector2f&, const Projection&,
                                        const Camera&) const,
                     &Viewport::unproject);

} // namespace sead
