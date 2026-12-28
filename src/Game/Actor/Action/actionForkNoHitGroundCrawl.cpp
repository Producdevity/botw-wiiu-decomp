// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoHitGroundCrawl.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

inline f32 invSqrtForkCrawl(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * 0.5);
    return -std::fmaf(est_sq, x, -3.0f) * half_est;
}

} // namespace

void ForkNoHitGroundCrawl::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mEndRadius_s, "EndRadius");
}

bool ForkNoHitGroundCrawl::init_(sead::Heap* heap) { return true; }

void ForkNoHitGroundCrawl::calc_() {
    botw::GuestLocal<be<f32>> delta_in(detail::readGlobal<f32>(0x1005694cu));
    botw::abi::call<void>(0x03794060u, &mSpeed, delta_in.ptr());

    void* actor = detail::ptrOf(mActor);
    const f32 px = detail::readField<f32>(actor, 0x204);
    const f32 py = detail::readField<f32>(actor, 0x214);
    const f32 pz = detail::readField<f32>(actor, 0x224);

    const sead::Vector3f* target = detail::ptrOf(mTargetPos_d);
    f32 dx = static_cast<f32>(target->x) - px;
    f32 dy = static_cast<f32>(target->y) - py;
    f32 dz = static_cast<f32>(target->z) - pz;

    const f32 zero = detail::readGlobal<f32>(0x10056940u);
    const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    f32 dist = len_sq;
    if (len_sq > zero) {
        const f32 inv = invSqrtForkCrawl(len_sq);
        dx *= inv;
        dy *= inv;
        dz *= inv;
        dist = len_sq * inv;
    }

    const f32 max_speed = static_cast<f32>(*detail::ptrOf(mMaxSpeed_s));
    botw::GuestLocal<be<f32>> clamped_speed(dist);
    const void* speed_arg = (dist < max_speed)
                                ? static_cast<const void*>(clamped_speed.ptr())
                                : static_cast<const void*>(detail::ptrOf(mMaxSpeed_s));
    botw::abi::call<void>(0x037941a4u, &mSpeed, speed_arg);
    botw::abi::call<void>(0x03793fccu, &mSpeed);

    const f32 cur_rate = static_cast<f32>(mRate);
    const f32 step = (dist - cur_rate >= 0.0f) ? cur_rate : dist;

    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = px + dx * step;
    pos->y = py + dy * step;
    pos->z = pz + dz * step;

    const f32 y_offset = detail::readGlobal<f32>(0x10056950u);
    const f32 ray_len = detail::readGlobal<f32>(0x10056954u);
    const f32 fallback_y = static_cast<f32>(pos->y) + y_offset;
    pos->y = static_cast<f32>(target->y) + y_offset;

    const auto& world_up = botw::global_at<sead::Vector3f, 0x10549de8u>();
    botw::GuestLocal<sead::Vector3f> neg_up;
    neg_up->x = -static_cast<f32>(world_up.x);
    neg_up->y = -static_cast<f32>(world_up.y);
    neg_up->z = -static_cast<f32>(world_up.z);

    if (botw::abi::call<u32>(0x02b67150u, pos.ptr(), pos.ptr(), neg_up.ptr(), ray_len) == 0u) {
        pos->y = fallback_y;
        botw::GuestLocal<sead::Vector3f> neg_up2;
        neg_up2->x = -static_cast<f32>(world_up.x);
        neg_up2->y = -static_cast<f32>(world_up.y);
        neg_up2->z = -static_cast<f32>(world_up.z);
        if (botw::abi::call<u32>(0x02b67150u, pos.ptr(), pos.ptr(), neg_up2.ptr(), ray_len) == 0u) {
            pos->y = static_cast<f32>(pos->y) - ray_len;
        }
    }

    botw::GuestLocal<std::array<be<u32>, 12>> mtx;
#if BOTW_GUEST_LAYOUT
    std::memcpy(mtx.ptr(), detail::fieldPtr(actor, 0x1f8), sizeof(*mtx));
#endif
    std::memcpy(&(*mtx)[3], &pos->x, sizeof(be<u32>));
    std::memcpy(&(*mtx)[7], &pos->y, sizeof(be<u32>));
    std::memcpy(&(*mtx)[11], &pos->z, sizeof(be<u32>));

    void* rigid_body = detail::readPtr(actor, 0xf4);
    if (rigid_body != nullptr) {
        botw::abi::call<void>(0x03489a80u, rigid_body, mtx.ptr(),
                              detail::readGlobal<f32>(0x10056958u));
    }

    const f32 ex = static_cast<f32>(pos->x) - static_cast<f32>(target->x);
    const f32 ez = static_cast<f32>(pos->z) - static_cast<f32>(target->z);
    const f32 xz_sq = std::fmaf(ex, ex, ez * ez);
    const f32 xz_dist = (xz_sq > zero) ? (invSqrtForkCrawl(xz_sq) * xz_sq) : (zero * xz_sq);
    if (xz_dist < static_cast<f32>(*detail::ptrOf(mEndRadius_s))) {
        detail::setFinished(this);
    }
}

void ForkNoHitGroundCrawl::leave_() {}

bool ForkNoHitGroundCrawl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c84u, 0x10488c80u, 0x10056930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056910u>>(type);
}

BOTW_EXPORT(0x02215e3c, &ForkNoHitGroundCrawl::loadParams_);

BOTW_EXPORT(0x0221599c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022159f0, &ForkNoHitGroundCrawl::init_);
BOTW_EXPORT(0x02215a5c, &ForkNoHitGroundCrawl::calc_);
BOTW_EXPORT(0x02215e38, &ForkNoHitGroundCrawl::leave_);
BOTW_EXPORT(0x02216290, &ForkNoHitGroundCrawl::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
