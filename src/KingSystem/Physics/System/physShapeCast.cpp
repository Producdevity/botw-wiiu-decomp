// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/System/physShapeCast.h"

#include <cstring>

#include "botw/globals.h"

namespace ksys::phys {

namespace {

#if BOTW_GUEST_LAYOUT
inline be<u32> beBits(u32 bits) {
    be<u32> out{};
    out = bits;
    return out;
}
#endif

} // namespace

bool ShapeCast::doExecuteQuery(void* cast_collector, ShapeCastAllCdPointCollector* start_collector,
                               u32 weld_closest_points, u32 only_lock_if_needed) {
#if BOTW_GUEST_LAYOUT
    ShapeCastBodyView* const body = mBody.get();
    const u32 layer_type = static_cast<u32>(body->mFlags) & 1u;
    void* const sys = botw::global_at<gptr<void>, kSystemInstancePtr>();
    const char* const lock_name = botw::guest_to_host<const char>(0x102cd240u);

    botw::abi::call<void>(kLockWorldFn, sys, layer_type, lock_name, 0u, only_lock_if_needed);

    alignas(16) botw::GuestLocal<ShapeCastLinearCastInput> input;
    std::memcpy(&input->mToX, &mTo.x, sizeof(u32));
    std::memcpy(&input->mToY, &mTo.y, sizeof(u32));
    std::memcpy(&input->mToZ, &mTo.z, sizeof(u32));
    input->mToW = beBits(0x00000000u);
    input->mMaxExtraPenetration = beBits(0x34000000u);
    input->mStartPointTolerance = beBits(0x34000000u);

    const u32 collector_vtbl = *botw::guest_to_host<be<u32>>(
        botw::host_to_guest(static_cast<u8*>(cast_collector) + 0x04u));
    const u32 reset_fn = *botw::guest_to_host<be<u32>>(collector_vtbl + 0x1cu);
    botw::abi::call<void>(reset_fn, cast_collector);

    if (static_cast<s32>(mHasExecuted) == 1)
        botw::abi::call<void>(kResetFn, this);

    u8* const world = botw::abi::call<u8*>(kGetHavokWorldFn, sys, layer_type);
    u8* const collision_input = *reinterpret_cast<gptr<u8>*>(world + 0x70u);
    *reinterpret_cast<be<u32>*>(collision_input + 0x04u) = weld_closest_points;

    const u32 do_cast_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x24u);
    botw::abi::call<void>(do_cast_fn, this, input.ptr(), cast_collector, start_collector);

    botw::abi::call<void>(kUnlockWorldFn, sys, layer_type, lock_name, 0u, only_lock_if_needed);

    const s32 num_start_hits = static_cast<s32>(start_collector->mNumHits);
    if (num_start_hits > 0) {
        ShapeCastRootCdPoint* const hits = start_collector->mHits.get();
        for (s32 i = 0; i < num_start_hits; ++i) {
            if (botw::abi::call<bool>(kRegisterContactPointFn, this, &hits[i], body, 1u)) {
                mHit = 1u;
                if (static_cast<s32>(mMode) == 0)
                    break;
            }
        }
    }

    mHitStart = mHit;

    const s32 mode = static_cast<s32>(mMode);
    if (mode == 2 || mHit == 0u) {
        s32 num_hits = 0;
        bool ok = false;
        ShapeCastAllCdPointCollector* all_collector = nullptr;
        ShapeCastFilteredCollector* filtered_collector = nullptr;

        if (mode == 0 || mode == 1) {
            filtered_collector = static_cast<ShapeCastFilteredCollector*>(cast_collector);
            const u32 collidable_b =
                *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(cast_collector) + 0x30u);
            ok = (collidable_b != 0u);
            num_hits = 1;
        } else {
            all_collector = static_cast<ShapeCastAllCdPointCollector*>(cast_collector);
            num_hits = static_cast<s32>(all_collector->mNumHits);
            ok = (num_hits > 0);
        }

        if (ok && num_hits > 0) {
            for (s32 i = 0; i < num_hits; ++i) {
                ShapeCastRootCdPoint* const point = (static_cast<s32>(mMode) == 2)
                                                        ? &all_collector->mHits[i]
                                                        : &filtered_collector->mHit;
                if (botw::abi::call<bool>(kRegisterContactPointFn, this, point, body, 0u))
                    mHit = 1u;
            }
        }

        mHitCast = mHit;
    }

    const u8 result = mHit;
    mHasExecuted = 1;
    return result != 0u;
#else
    (void)cast_collector;
    (void)start_collector;
    (void)weld_closest_points;
    (void)only_lock_if_needed;
    return false;
#endif
}

BOTW_EXPORT(0x034d0dd8, &ShapeCast::doExecuteQuery);

} // namespace ksys::phys
