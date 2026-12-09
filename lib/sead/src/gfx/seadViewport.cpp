// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "gfx/seadViewport.h"

#include "botw/abi.h"

namespace sead {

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
