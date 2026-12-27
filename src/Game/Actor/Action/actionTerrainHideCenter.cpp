// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTerrainHideCenter.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

struct TimingHandlePair {
    gptr<u8> entry{};
    u8 flag{};
    BOTW_PAD(0x05, 0x03);
};
BOTW_CHECK_SIZE(TimingHandlePair, 0x08);

f32 invSqrt(f32 x, f32 half, f32 three) {
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est = static_cast<f32>(estimate);
    return -std::fmaf(est * est, x, -three) * (est * half);
}

u64 readScaledTickFreq() {
    const u64 freq = (static_cast<u64>(detail::readGlobal<u32>(0x1054ab18u)) << 32) |
                     static_cast<u64>(detail::readGlobal<u32>(0x1054ab1cu));
    return freq * 5ull;
}

void finishTimingAndApply(TerrainHideCenter* self, void* world_mgr, u64 scaled_freq, u32 flag_a,
                          u32 flag_b, u32 flag_c) {
    botw::GuestLocal<TimingHandlePair> pair;
    botw::abi::call<void>(0x0326f0bcu, detail::fieldPtr(world_mgr, 0x10), pair.ptr(),
                          botw::global_ptr_at<u8, 0x1029be18u>(), flag_a, flag_b, flag_c);
    if (u8* entry = detail::ptrOf(pair->entry)) {
        detail::writeField<u32>(entry, 0x18, 101u);
    }
    if (u8* entry = detail::ptrOf(pair->entry)) {
        detail::writeField<u32>(entry, 0x24, static_cast<u32>(scaled_freq));
        detail::writeField<u32>(entry, 0x20, static_cast<u32>(scaled_freq >> 32));
        if (pair->flag != 0u) {
            detail::writeField<u8>(detail::ptrOf(pair->entry), 0x2c, static_cast<u8>(1u));
        }
    }
    botw::abi::call<void>(0x0326e730u, self, flag_a, flag_b, flag_c, 0u);
}

} // namespace

bool TerrainHideCenter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049013cu, 0x1049293cu, 0x1029bdc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029bdb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029bda0u>>(type);
}

bool TerrainHideCenter::init_(sead::Heap* heap) {
    (void)heap;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
    return true;
}

void TerrainHideCenter::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    if (val_1 == 0) {
        return;
    }
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
    botw::abi::tail_call<void>(0x0326e730u, this, 1u, 1u, 1u, 1u);
}

void TerrainHideCenter::calc_() {
    void* world_mgr = detail::readGlobalPtr<void>(0x1046cd00u);
    void* target_provider = detail::readPtr<void>(world_mgr, 0x90);
    if (target_provider == nullptr) {
        finishTimingAndApply(this, world_mgr, readScaledTickFreq(), 1u, 1u, 1u);
        return;
    }

    const f32 dist_min = detail::readGlobal<f32>(0x1029bdd4u);
    const f32 dist_max = detail::readGlobal<f32>(0x1029bdd8u);
    const f32 dist_range = detail::readGlobal<f32>(0x1029bddcu);
    void* target = detail::vcallAt<void*>(target_provider, 0x0, 0x29c);

    const f32 target_x = detail::readField<f32>(target, 0x204);
    const f32 target_y = detail::readField<f32>(target, 0x214);
    const f32 target_z = detail::readField<f32>(target, 0x224);

    void* actor = detail::ptrOf(mActor);
    const f32 actor_x = detail::readField<f32>(actor, 0x204);
    const f32 actor_y = detail::readField<f32>(actor, 0x214);
    const f32 actor_z = detail::readField<f32>(actor, 0x224);

    const f32 dx = target_x - actor_x;
    const f32 dz = target_z - actor_z;
    const f32 sq_xz = std::fmaf(dx, dx, dz * dz);
    const f32 eps = detail::readGlobal<f32>(0x1029bdd0u);

    f32 dist;
    if (sq_xz > eps) {
        const f32 half = detail::readGlobal<f32>(0x1029bde0u);
        const f32 three = detail::readGlobal<f32>(0x1029bde4u);
        dist = invSqrt(sq_xz, half, three) * sq_xz;
    } else {
        dist = eps * sq_xz;
    }

    if (dist > dist_max) {
        finishTimingAndApply(this, world_mgr, readScaledTickFreq(), 1u, 1u, 1u);
        return;
    }

    const f32 t = (dist - dist_min) / dist_range;
    f32 clamped_t = t;
    if (t < eps) {
        clamped_t = eps;
    } else {
        const f32 max_t = detail::readGlobal<f32>(0x1029bde8u);
        if (clamped_t > max_t) {
            clamped_t = max_t;
        }
    }

    const f32 scale = std::fmaf(clamped_t, detail::readGlobal<f32>(0x1029bdecu),
                                detail::readGlobal<f32>(0x1029bdf0u));
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = (target_x - actor_x) * scale + actor_x;
    pos->y = (target_y - actor_y) * scale + actor_y;
    pos->z = (target_z - actor_z) * scale + actor_z;

    void* dbg_mgr = detail::readGlobalPtr<void>(0x1047bf14u);
    botw::abi::call<void>(0x036f3768u, dbg_mgr, 0u, pos.ptr(), 0u);

    const f32 threshold = detail::readGlobal<f32>(0x1029bdf4u);
    const u32 flag_a = (t > threshold) ? 1u : 0u;
    const u32 flag_b = (t > eps) ? 1u : 0u;
    const u32 flag_c = 0u;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(1u));

    botw::GuestLocal<TimingHandlePair> pair2;
    botw::abi::call<void>(0x0326f0bcu, detail::fieldPtr(world_mgr, 0x10), pair2.ptr(),
                          botw::global_ptr_at<u8, 0x1029bdf8u>(), scale, t);
    if (u8* entry2 = detail::ptrOf(pair2->entry)) {
        detail::writeField<u32>(entry2, 0x18, 100u);
    }

    const u64 scaled_freq = readScaledTickFreq();
    if (u8* entry2 = detail::ptrOf(pair2->entry)) {
        detail::writeField<u32>(entry2, 0x24, static_cast<u32>(scaled_freq));
        detail::writeField<u32>(entry2, 0x20, static_cast<u32>(scaled_freq >> 32));
        if (pair2->flag != 0u) {
            detail::writeField<u8>(detail::ptrOf(pair2->entry), 0x2c, static_cast<u8>(1u));
        }
    }

    finishTimingAndApply(this, world_mgr, scaled_freq, flag_a, flag_b, flag_c);
}

BOTW_EXPORT(0x0326ea10, &TerrainHideCenter::init_);
BOTW_EXPORT(0x0326ea24, &TerrainHideCenter::calc_);
BOTW_EXPORT(0x0326eef4, &TerrainHideCenter::leave_);
BOTW_EXPORT(0x0326f000, &TerrainHideCenter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
