// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "gfx/seadViewport.h"

#include <limits>

#include "botw/abi.h"
#include "botw/globals.h"

namespace sead {

namespace {

Viewport* allocateViewport(Viewport* storage) {
    if (storage)
        return storage;
    return botw::abi::call<Viewport*>(0x0308e578u, static_cast<u32>(sizeof(Viewport)));
}

void initDevicePosture(Viewport* viewport) {
#if BOTW_GUEST_LAYOUT
    viewport->mVtable = gptr<const void>::from_raw(0x1027b78cu);
#endif
    viewport->mDevicePosture = botw::global_at<be<s32>, 0x1046c930u>();
}

void setBounds(BoundBox2f& box, f32 x, f32 y, f32 right, f32 top) {
    if (x < right) {
        box.mMin.x = x;
        box.mMax.x = right;
    } else {
        box.mMin.x = right;
        box.mMax.x = x;
    }
    if (y < top) {
        box.mMin.y = y;
        box.mMax.y = top;
    } else {
        box.mMin.y = top;
        box.mMax.y = y;
    }
}

} // namespace

Viewport* Viewport::construct(Viewport* storage) {
    auto* viewport = allocateViewport(storage);
    if (viewport) {
        constexpr f32 limit = std::numeric_limits<f32>::max();
        viewport->mMin = {limit, limit};
        viewport->mMax = {-limit, -limit};
        initDevicePosture(viewport);
    }
    return viewport;
}

Viewport* Viewport::constructWithSize(Viewport* storage, f32 x, f32 y, f32 width, f32 height) {
    auto* viewport = allocateViewport(storage);
    if (viewport) {
        setBounds(*viewport, x, y, x + width, y + height);
        initDevicePosture(viewport);
    }
    return viewport;
}

void Viewport::setToFrameBuffer(const LogicalFrameBuffer& fb) {
    const auto& size = fb.mVirtualSize;
    switch (mDevicePosture) {
    case 0:
    case 3:
    case 4:
    case 5:
        setBounds(*this, 0.0f, 0.0f, size.x, size.y);
        break;
    case 1:
    case 2:
        setBounds(*this, 0.0f, 0.0f, size.y, size.x);
        break;
    }
}

void Viewport::getOnFrameBufferPos(Vector2f* dst, const LogicalFrameBuffer& fb) const {
    *dst = mMin;
    const auto origin = *dst;
    const f32 viewportWidth = getSizeX();
    const f32 viewportHeight = getSizeY();
    switch (mDevicePosture) {
    case 1:
        dst->x = origin.y;
        dst->y = fb.mVirtualSize.y - viewportWidth - origin.x;
        break;
    case 2:
        dst->y = origin.x;
        dst->x = fb.mVirtualSize.x - viewportHeight - origin.y;
        break;
    case 3:
        dst->x = fb.mVirtualSize.x - viewportWidth - origin.x;
        dst->y = fb.mVirtualSize.y - viewportHeight - origin.y;
        break;
    case 4:
        dst->x = fb.mVirtualSize.x - viewportWidth - origin.x;
        break;
    case 5:
        dst->y = fb.mVirtualSize.y - viewportHeight - origin.y;
        break;
    }

    dst->x /= fb.mVirtualSize.x;
    dst->y /= fb.mVirtualSize.y;
    const f32 width = fb.mPhysicalArea.getSizeX();
    const f32 height = fb.mPhysicalArea.getSizeY();
    dst->x *= width;
    dst->y *= height;
    dst->x += fb.mPhysicalArea.mMin.x;
    dst->y += fb.mPhysicalArea.mMin.y;
}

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

namespace {

struct GraphicsDevice {
    BOTW_PAD(0x00, 0x0c);
    gptr<const be<u32>> vtable;
};
BOTW_CHECK_SIZE(GraphicsDevice, 0x10);
BOTW_CHECK_OFFSET(GraphicsDevice, vtable, 0x0c);

struct FrameBufferRect {
    Vector2f position;
    Vector2f size;

    FrameBufferRect(const Viewport& viewport, const LogicalFrameBuffer& fb) {
        viewport.getOnFrameBufferPos(&position, fb);
        viewport.getOnFrameBufferSize(&size, fb);
        position.y = fb.mPhysicalArea.getSizeY() - size.y - position.y;
    }

    void apply(u32 offset) const {
#if BOTW_GUEST_LAYOUT
        GraphicsDevice* device = botw::global_at<gptr<GraphicsDevice>, 0x1046c92cu>();
        const u32 target = device->vtable[offset / sizeof(u32)];
        botw::abi::call<void>(target, device, static_cast<f32>(position.x),
                              static_cast<f32>(position.y), static_cast<f32>(size.x),
                              static_cast<f32>(size.y));
#else
        (void)offset;
#endif
    }
};

constexpr u32 kSetViewport = 0x24;
constexpr u32 kSetScissor = 0x2c;

} // namespace

void Viewport::apply(DrawContext*, const LogicalFrameBuffer& fb) const {
    const FrameBufferRect rect(*this, fb);
    rect.apply(kSetViewport);
    rect.apply(kSetScissor);
}

void Viewport::applyViewport(DrawContext*, const LogicalFrameBuffer& fb) const {
    FrameBufferRect(*this, fb).apply(kSetViewport);
}

void Viewport::applyScissor(DrawContext*, const LogicalFrameBuffer& fb) const {
    FrameBufferRect(*this, fb).apply(kSetScissor);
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

BOTW_EXPORT(0x030c3ef8, &Viewport::construct);
BOTW_EXPORT(0x030c3fc4, &Viewport::constructWithSize);
BOTW_EXPORT(0x030c40dc, &Viewport::setToFrameBuffer);
BOTW_EXPORT(0x030c4238, &Viewport::getOnFrameBufferPos);
BOTW_EXPORT(0x030c4448, &Viewport::getOnFrameBufferSize);
BOTW_EXPORT(0x030c44cc, &Viewport::apply);
BOTW_EXPORT(0x030c4564, &Viewport::applyViewport);
BOTW_EXPORT(0x030c45d0, &Viewport::applyScissor);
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
