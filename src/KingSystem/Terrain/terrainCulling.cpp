// Names are inferred from how the members are used.
#include "botw/abi.h"
#include "math/seadPpcMath.h"
#include "math/seadVector.h"

namespace ksys::terrain {

namespace {

using sead::Vector2f;
using sead::Vector3f;
using sead::ppc::madd;

/// Points in front of the plane have a positive distance.
struct Plane {
    /// The products of x and y are rounded before they are added.
    f32 dot(f32 x, f32 y, f32 z) const { return madd(mNormal.z, z, mNormal.x * x + mNormal.y * y); }

    Vector3f mNormal;
    be<f32> mDistance;
};
BOTW_CHECK_SIZE(Plane, 0x10);

struct View {
    static constexpr u32 cMaxPlanes = 24;

    const Plane& getPlane(s32 index) const {
        return mPlanes[static_cast<u32>(index) < cMaxPlanes ? index : 0];
    }

    BOTW_PAD(0x000, 0x3dc);
    be<s32> mNumPlanes;
    Plane mPlanes[cMaxPlanes];
    BOTW_PAD(0x560, 0x14);
};
BOTW_CHECK_SIZE(View, 0x574);
BOTW_CHECK_OFFSET(View, mPlanes, 0x3e0);

/// Returns the first view for invalid indices.
struct ViewList {
    const View* getView(u32 index) const {
        const View* views = mViews;
        return index < mNumViews ? &views[index] : views;
    }

    BOTW_PAD(0x000, 0x1c8);
    be<s32> mNumActiveViews;
    BOTW_PAD(0x1cc, 0xa0);
    be<u32> mNumViews;
    gptr<const View> mViews;
};
BOTW_CHECK_OFFSET(ViewList, mNumActiveViews, 0x1c8);
BOTW_CHECK_OFFSET(ViewList, mNumViews, 0x26c);

struct Rect {
    Vector2f mMin;
    Vector2f mMax;
};
BOTW_CHECK_SIZE(Rect, 0x10);

struct Box {
    Vector3f mMin;
    Vector3f mMax;
};
BOTW_CHECK_SIZE(Box, 0x18);

/// Places tiles of the terrain in the world.
struct Placement {
    be<f32> mScale;
    be<f32> mUnused;
    Vector2f mOffset;
};
BOTW_CHECK_SIZE(Placement, 0x10);

/// Only x and z are set.
void setBoxFromRect(Box* box, const Vector2f* min, const Vector2f* max, const Placement* place) {
    box->mMin.x = madd(min->x, place->mScale, place->mOffset.x);
    box->mMin.z = madd(min->y, place->mScale, place->mOffset.y);
    box->mMax.x = madd(max->x, place->mScale, place->mOffset.x);
    box->mMax.z = madd(max->y, place->mScale, place->mOffset.y);
}

/// Like setBoxFromRect, for a part of the rectangle whose coordinates go from 0 to 1.
void setBoxFromPart(Box* box, const Vector2f* min, const Vector2f* max, const Placement* place,
                    const Rect* part) {
    const auto interpolate = [](f32 from, f32 to, f32 t) { return madd(to - from, t, from); };
    box->mMin.x = madd(interpolate(min->x, max->x, part->mMin.x), place->mScale, place->mOffset.x);
    box->mMin.z = madd(interpolate(min->y, max->y, part->mMin.y), place->mScale, place->mOffset.y);
    box->mMax.x = madd(interpolate(min->x, max->x, part->mMax.x), place->mScale, place->mOffset.x);
    box->mMax.z = madd(interpolate(min->y, max->y, part->mMax.y), place->mScale, place->mOffset.y);
}

} // namespace

/// Checks which tiles of the terrain are visible.
class TileCuller {
  public:
    enum Visibility : s32 {
        cVisibility_Hidden = 0,
        cVisibility_Partial = 1,
        cVisibility_Full = 2,
    };

    s32 checkTile(const Rect* rect);
    bool isPartVisible(const Rect* rect, const Rect* part);
    bool isPartInShadowVolume(const Rect* rect, const Rect* part);
    void addMargin();

    void updateHeights() {
        constexpr u32 cVtableOffset = 0x34;
        const u8* vtable = mVtable;
        botw::abi::call<void>(*reinterpret_cast<const be<u32>*>(vtable + cVtableOffset), this);
    }
    bool isBoxVisible() const;

    gptr<const u8> mVtable;
    Box mBox;
    Placement mPlacement;
    be<f32> mMargin;
    BOTW_PAD(0x30, 0x04);
    u8 mCheckPartial;
    BOTW_PAD(0x35, 0x03);
    gptr<const ViewList> mViews;
    be<u32> mViewIndex;
    BOTW_PAD(0x40, 0x19c);
    Plane mShadowPlanes[6];
    BOTW_PAD(0x23c, 0x18);
    Box mShadowBox;
};

BOTW_CHECK_OFFSET(TileCuller, mPlacement, 0x1c);
BOTW_CHECK_OFFSET(TileCuller, mMargin, 0x2c);
BOTW_CHECK_OFFSET(TileCuller, mCheckPartial, 0x34);
BOTW_CHECK_OFFSET(TileCuller, mViews, 0x38);
BOTW_CHECK_OFFSET(TileCuller, mShadowPlanes, 0x1dc);
BOTW_CHECK_OFFSET(TileCuller, mShadowBox, 0x254);

/// The box is hidden if its innermost corner is outside of a plane.
bool TileCuller::isBoxVisible() const {
    const View* view = mViews->getView(mViewIndex);
    const s32 num_planes = view->mNumPlanes;
    for (s32 i = 0; i < num_planes; ++i) {
        const Plane& plane = view->getPlane(i);
        const f32 x = 0.0f < plane.mNormal.x ? mBox.mMin.x : mBox.mMax.x;
        const f32 y = 0.0f < plane.mNormal.y ? mBox.mMin.y : mBox.mMax.y;
        const f32 z = 0.0f < plane.mNormal.z ? mBox.mMin.z : mBox.mMax.z;
        if (plane.dot(x, y, z) - plane.mDistance > 0.0f)
            return false;
    }
    return true;
}

s32 TileCuller::checkTile(const Rect* rect) {
    setBoxFromRect(&mBox, &rect->mMin, &rect->mMax, &mPlacement);
    updateHeights();
    if (!isBoxVisible())
        return cVisibility_Hidden;
    if (mCheckPartial == 0)
        return cVisibility_Full;

    constexpr f32 cTolerance = 0.1f;
    const f32 x = (mBox.mMin.x + mBox.mMax.x) * 0.5f;
    const f32 y = (mBox.mMin.y + mBox.mMax.y) * 0.5f;
    const f32 z = (mBox.mMin.z + mBox.mMax.z) * 0.5f;
    const View* view = mViews->getView(mViewIndex);
    const s32 num_planes = view->mNumPlanes;
    for (s32 i = 0; i < num_planes; ++i) {
        const Plane& plane = view->getPlane(i);
        if (cTolerance < plane.dot(x, y, z) - plane.mDistance)
            return cVisibility_Partial;
    }
    return cVisibility_Full;
}

bool TileCuller::isPartVisible(const Rect* rect, const Rect* part) {
    setBoxFromPart(&mBox, &rect->mMin, &rect->mMax, &mPlacement, part);
    updateHeights();
    return isBoxVisible();
}

bool TileCuller::isPartInShadowVolume(const Rect* rect, const Rect* part) {
    setBoxFromPart(&mBox, &rect->mMin, &rect->mMax, &mPlacement, part);
    updateHeights();

    if (mShadowBox.mMax.x < mBox.mMin.x || mBox.mMax.x < mShadowBox.mMin.x ||
        mShadowBox.mMax.y < mBox.mMin.y || mBox.mMax.y < mShadowBox.mMin.y ||
        mShadowBox.mMax.z < mBox.mMin.z || mBox.mMax.z < mShadowBox.mMin.z)
        return false;
    for (const Plane& plane : mShadowPlanes) {
        const auto pick = [](f32 normal, f32 min, f32 max) {
            return sead::ppc::select(-normal, max, min);
        };
        const f32 x = pick(plane.mNormal.x, mBox.mMin.x, mBox.mMax.x);
        const f32 y = pick(plane.mNormal.y, mBox.mMin.y, mBox.mMax.y);
        const f32 z = pick(plane.mNormal.z, mBox.mMin.z, mBox.mMax.z);
        if (plane.mDistance + plane.dot(x, y, z) > 0.0f)
            return false;
    }
    return true;
}

void TileCuller::addMargin() {
    mBox.mMin.x = mBox.mMin.x - mMargin;
    mBox.mMin.z = mBox.mMin.z - mMargin;
    mBox.mMax.x = mBox.mMax.x + mMargin;
    mBox.mMax.z = mBox.mMax.z + mMargin;
}

namespace {

struct Sphere {
    Vector3f mCenter;
    be<f32> mRadius;
};

/// Returns a bit for each view that a sphere is visible in. Bits of excluded views are not set.
[[maybe_unused]] u32 getVisibleViews(const ViewList* list, const Sphere* sphere, u32 unused,
                                     const be<u32>* excluded_views) {
    const u32 excluded = *excluded_views;
    u32 visible = 0;
    const s32 num_views = list->mNumActiveViews;
    for (s32 i = 0; i < num_views; ++i) {
        const u32 bit = sead::ppc::shiftLeft(1, static_cast<u32>(i));
        if ((excluded & bit) != 0)
            continue;
        const f32 radius = sphere->mRadius;
        if (!(radius > 0.0f))
            continue;
        const View* view = list->getView(static_cast<u32>(i));
        const s32 num_planes = view->mNumPlanes;
        bool is_visible = true;
        for (s32 j = 0; j < num_planes && is_visible; ++j) {
            const Plane& plane = view->getPlane(j);
            const f32 distance = plane.dot(sphere->mCenter.x, sphere->mCenter.y, sphere->mCenter.z);
            is_visible = !(radius < distance - plane.mDistance);
        }
        if (is_visible)
            visible |= bit;
    }
    return visible;
}

/// A convex volume that is given by a point and a normal for each of its sides.
struct ConvexVolume {
    static constexpr s32 cNumSides = 6;

    Vector3f mPoints[cNumSides];
    BOTW_PAD(0x48, 0x90);
    Vector3f mNormals[cNumSides];
    BOTW_PAD(0x120, 0x2c);
};
BOTW_CHECK_SIZE(ConvexVolume, 0x14c);
BOTW_CHECK_OFFSET(ConvexVolume, mNormals, 0xd8);

struct ConvexVolumeList {
    static constexpr u32 cMaxVolumes = 512;

    BOTW_PAD(0x00, 0x08);
    ConvexVolume mVolumes[cMaxVolumes];
};
BOTW_CHECK_OFFSET(ConvexVolumeList, mVolumes, 0x08);

/// Checks whether a point is further inside than a distance from every side.
[[maybe_unused]] bool isInsideVolume(const ConvexVolumeList* list, const Vector3f* position,
                                     const be<f32>* distance, const be<u32>* volume_index) {
    const u32 index = *volume_index;
    const ConvexVolume& volume = list->mVolumes[index < ConvexVolumeList::cMaxVolumes ? index : 0];
    const f32 min_distance = *distance;
    for (s32 i = 0; i < ConvexVolume::cNumSides; ++i) {
        const Vector3f& point = volume.mPoints[i];
        const Vector3f& normal = volume.mNormals[i];
        const f32 x = position->x - point.x;
        const f32 y = position->y - point.y;
        const f32 z = position->z - point.z;
        if (!(madd(z, normal.z, x * normal.x + y * normal.y) > min_distance))
            return false;
    }
    return true;
}

} // namespace

BOTW_EXPORT(0x030f6964, &isInsideVolume);
BOTW_EXPORT(0x036ce39c, &setBoxFromRect);
BOTW_EXPORT(0x036ce424, &setBoxFromPart);
BOTW_EXPORT(0x036cffdc, &TileCuller::addMargin);
BOTW_EXPORT(0x036d0014, &TileCuller::checkTile);
BOTW_EXPORT(0x036d0320, &TileCuller::isPartVisible);
BOTW_EXPORT(0x036d0e40, &TileCuller::isPartInShadowVolume);
BOTW_EXPORT(0x03b0c6f4, &getVisibleViews);

} // namespace ksys::terrain
