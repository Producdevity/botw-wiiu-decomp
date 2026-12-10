// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "math/seadBoundBox.h"

#include "botw/abi.h"

#include <cstring>

namespace sead {

namespace {

inline void copyQuietF32(be<f32>& dst, f32 val) { dst = static_cast<f32>(static_cast<f64>(val)); }

[[maybe_unused]] f32 calcPointToBoxSquaredDistance2f(const Vector2f& point, const Vector2f& min,
                                                     const Vector2f& max, Vector2f* out_clamped) {
    const f32 px = point.x;
    const f32 min_x = min.x;
    f32 cx = px;
    f32 dist_sq = 0.0f;

    if (px < min_x) {
        cx = min_x;
        const f32 dx = cx - px;
        dist_sq = dx * dx;
    } else {
        const f32 max_x = max.x;
        if (px > max_x) {
            cx = max_x;
            const f32 dx = cx - px;
            dist_sq = dx * dx;
        }
    }
    if (out_clamped != nullptr)
        copyQuietF32(out_clamped->x, cx);

    const f32 py = point.y;
    const f32 min_y = min.y;
    f32 cy = py;
    if (py < min_y) {
        cy = min_y;
        const f32 dy = cy - py;
        dist_sq += dy * dy;
    } else {
        const f32 max_y = max.y;
        if (py > max_y) {
            cy = max_y;
            const f32 dy = cy - py;
            dist_sq += dy * dy;
        }
    }
    if (out_clamped != nullptr)
        copyQuietF32(out_clamped->y, cy);

    return dist_sq;
}

} // namespace

BOTW_EXPORT(0x030c4a28, &calcPointToBoxSquaredDistance2f);

} // namespace sead
