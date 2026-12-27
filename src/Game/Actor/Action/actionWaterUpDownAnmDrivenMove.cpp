// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterUpDownAnmDrivenMove.h"

#include <array>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct RangePair {
    be<u32> lo{};
    be<u32> hi{};
};
BOTW_CHECK_SIZE(RangePair, 0x08);

f32 scaleComponentByReduceRatio(const gptr<const be<f32>>& ratio_param, f32 value, f32 zero) {
    const f32 ratio = detail::readField<f32>(detail::ptrOf(ratio_param), 0x0);
    const bool neg = ratio < zero;
    const f32 abs_ratio = neg ? -ratio : ratio;
    void* mgr = detail::readGlobalPtr<void>(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 idx = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    void* slot = detail::fieldPtr(mgr, 0xc0 + (idx < 3u ? static_cast<s32>(idx * 4u) : 0));
    const f32 dt = detail::readField<f32>(detail::readPtr<void>(slot, 0x0), 0x0);
    const f32 factor = botw::abi::call<f32>(0x0421067cu, abs_ratio, dt);
    return value * (neg ? -factor : factor);
}

} // namespace

void WaterUpDownAnmDrivenMove::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mTargetDepth_s, "TargetDepth");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool WaterUpDownAnmDrivenMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048afa8u, 0x1048afacu, 0x100bbec0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bbeb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bbea0u>>(type);
}

void WaterUpDownAnmDrivenMove::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* as_ctrl = detail::readPtr<void>(actor, 0x394);
    void* sub = nullptr;
    if (as_ctrl == nullptr || (sub = botw::abi::call<void*>(0x037966a8u, actor)) == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<sead::SafeString> tag(sead::SafeString::fromGuestAddr(0x10263a00u));
    botw::GuestLocal<RangePair> range_a{};
    range_a->lo = detail::readGlobal<u32>(0x100bbe98u);
    range_a->hi = detail::readGlobal<u32>(0x100bbe9cu);
    const u32 found_tag =
        botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x2fu, tag.ptr(), 0u, 0u, range_a.ptr(), 1u);
    const f32 min_scale = detail::readGlobal<f32>(0x100bbee0u);
    if (found_tag != 0u) {
        const f32 default_denom = detail::readGlobal<f32>(0x100bbed0u);
        botw::GuestLocal<be<f32>> parsed_denom(default_denom);
        if (botw::abi::call<u32>(0x030b3e24u, parsed_denom.ptr(), tag.ptr()) != 0u) {
            const f32 val = static_cast<f32>(*parsed_denom);
            const f32 lo = detail::readGlobal<f32>(0x100bbee4u);
            const f32 hi = detail::readGlobal<f32>(0x100bbee8u);
            if (!(lo > val) && !(val > hi)) {
                *parsed_denom = default_denom;
            }
        }
        const f32 cur_depth = botw::abi::call<f32>(0x024613d4u, this);
        const f32 target_depth = detail::readField<f32>(detail::ptrOf(mTargetDepth_s), 0x0);
        const f32 ratio = (cur_depth - target_depth) / static_cast<f32>(*parsed_denom);
        detail::writeField<f32>(this, 0x28, (ratio < min_scale) ? min_scale : ratio);
    }

    botw::GuestLocal<RangePair> range_b{};
    range_b->lo = detail::readGlobal<u32>(0x100bbe90u);
    range_b->hi = detail::readGlobal<u32>(0x100bbe94u);
    const u32 has_anm_move =
        botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x2fu, 0u, 0u, 0u, range_b.ptr(), 1u);
    if (has_anm_move != 0u) {
        botw::GuestLocal<std::array<be<u32>, 3>> pos_out{};
        botw::abi::call<void>(0x0344a890u, sub, pos_out.ptr());
        botw::GuestLocal<sead::Vector3f> vel{};
        std::memcpy(vel.ptr(), pos_out.ptr(), sizeof(sead::Vector3f));

        void* as_vel = botw::abi::call<void*>(0x0370eda4u, as_ctrl);
        const f32 fps_scale = detail::readGlobal<f32>(0x100bbeecu);
        const f32 y_scale = detail::readField<f32>(this, 0x28);
        const f32 as_y = detail::readField<f32>(as_vel, 0x4);
        vel->y = (as_y * fps_scale) * y_scale;

        vel->x =
            scaleComponentByReduceRatio(mPosReduceRatio_s, static_cast<f32>(vel->x), min_scale);
        vel->z =
            scaleComponentByReduceRatio(mPosReduceRatio_s, static_cast<f32>(vel->z), min_scale);
        botw::abi::call<void>(0x0344ae90u, sub, vel.ptr());
    } else {
        const f32 reduce_ratio = detail::readField<f32>(detail::ptrOf(mPosReduceRatio_s), 0x0);
        botw::abi::call<void>(0x02b741a4u, detail::ptrOf(mActor), reduce_ratio);
    }

    detail::vcallAt<void>(this, 0x0c, 0x104, sub);
    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        detail::setFinished(this);
    }
    botw::abi::call<void>(0x02b2586cu, detail::fieldPtr(this, 0x34), detail::ptrOf(mActor));
}

void WaterUpDownAnmDrivenMove::leave_() {
    u32 res_1 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x2c), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x2c), res_1);
}

BOTW_EXPORT(0x0246144c, &WaterUpDownAnmDrivenMove::calc_);
BOTW_EXPORT(0x024618d8, &WaterUpDownAnmDrivenMove::leave_);
BOTW_EXPORT(0x02461918, &WaterUpDownAnmDrivenMove::loadParams_);
BOTW_EXPORT(0x02461b10, &WaterUpDownAnmDrivenMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
