// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsWaterBattleRoot.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct WaterActorAccess {
    u8 flag0{};
    u8 pad1[3]{};
    gptr<void> proc{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(WaterActorAccess, 0x0c);

} // namespace

bool RemainsWaterBattleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d76cu, 0x1048d768u, 0x10148f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10148efcu>>(type);
}

bool RemainsWaterBattleRoot::init_(sead::Heap* heap) { return true; }

void RemainsWaterBattleRoot::loadParams_() {
    getStaticParam(&mCallClearDemoTimer_s, "CallClearDemoTimer");
    getStaticParam(&mAfterDamageTimer_s, "AfterDamageTimer");
    getStaticParam(&mAfterPaooonTimer_s, "AfterPaooonTimer");
    getStaticParam(&mAfterHellTimer_s, "AfterHellTimer");
    getStaticParam(&mFirstBulletTimer_s, "FirstBulletTimer");
    getAITreeVariable(&mRemainsWaterBattleInfo_a, "RemainsWaterBattleInfo");
}

bool RemainsWaterBattleRoot::handleMessage_(const ksys::Message& message) {
    if (msgType(message) != 0x08000069u)
        return false;
    fieldAt<u8>(this, 0x71u) = 1u;
    if (auto* sub = botw::abi::call<u8*>(0x028638fcu, this)) {
        fieldAt<u8>(sub, 0x18u) = 1u;
        fieldAt<be<s32>>(sub, 0x1cu) = static_cast<s32>(fieldAt<be<s32>>(sub, 0x1cu)) + 1;
    }
    const f32 after_damage = static_cast<f32>(*rawPtr(mAfterDamageTimer_s));
    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x10148f78u>());
    fieldAt<be<f32>>(this, 0x64u) = zero;
    fieldAt<be<f32>>(this, 0x60u) = after_damage;
    fieldAt<u8>(this, 0x6du) = 0u;
    fieldAt<be<f32>>(this, 0x5cu) = after_damage;
    if (auto* global_obj = rawPtr(botw::global_at<gptr<u8>, 0x10463780u>())) {
        fieldAt<u8>(global_obj, 0xceu) = 1u;
    }
    return true;
}

void RemainsWaterBattleRoot::calc_() {
    const f32 c_fc8 = static_cast<f32>(botw::global_at<be<f32>, 0x10148fc8u>());
    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x10148f88u>());

    if (static_cast<f32>(fieldAt<be<f32>>(this, 0x4cu)) > zero) {
        auto* actor = rawPtr(mActor);
        if (fieldAt<be<u32>>(actor, 0xfcu) == 0u) {
            const auto* flags_ptr = rawPtr(fieldAt<gptr<be<u32>>>(actor, 0x4fcu));
            if (flags_ptr == nullptr || ((static_cast<u32>(*flags_ptr) >> 17) & 1u) != 0u) {
                botw::abi::call<void>(0x03125264u, reinterpret_cast<u8*>(this) + 0x48u);
                if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x4cu)) > zero)) {
                    botw::abi::call<void>(0x02863b84u, this);
                    const f32 dur = static_cast<f32>(*rawPtr(mCallClearDemoTimer_s));
                    const f32 next = dur + dur + c_fc8;
                    fieldAt<be<u32>>(this, 0x54u) = botw::global_at<be<u32>, 0x10148f78u>();
                    fieldAt<be<f32>>(this, 0x50u) = next;
                    fieldAt<be<f32>>(this, 0x4cu) = next;
                }
            }
        }
    }

    auto is_child = [this](const char* name) -> u32 {
        botw::GuestLocal<sead::SafeString> key(name);
        return botw::abi::call<u32>(0x037b82e8u, this, key.ptr());
    };

    bool has_active_child = true;
    if (is_child(botw::global_ptr_at<const char, 0x10148fe0u>()) == 0u &&
        is_child(botw::global_ptr_at<const char, 0x10148fecu>()) == 0u &&
        is_child(botw::global_ptr_at<const char, 0x10149004u>()) == 0u &&
        is_child(botw::global_ptr_at<const char, 0x10149014u>()) == 0u) {
        has_active_child = false;
    }

    auto* sub = botw::abi::call<u8*>(0x028638fcu, this);
    if (sub == nullptr)
        return;

    fieldAt<u8>(sub, 0x17u) = 0u;
    if (static_cast<f32>(fieldAt<be<f32>>(this, 0x5cu)) > zero) {
        botw::abi::call<void>(0x03125264u, reinterpret_cast<u8*>(this) + 0x58u);
        if (static_cast<f32>(fieldAt<be<f32>>(this, 0x5cu)) > zero)
            fieldAt<u8>(sub, 0x17u) = 1u;
    }

    botw::abi::call<void>(0x02863b90u, this);
    if (fieldAt<u8>(this, 0x6du) != 0u || fieldAt<u8>(this, 0x6eu) != 0u)
        fieldAt<u8>(sub, 0x17u) = 1u;
    if (fieldAt<u8>(this, 0x6fu) != 0u || fieldAt<u8>(this, 0x70u) != 0u) {
        fieldAt<u8>(this, 0x70u) = 0u;
        fieldAt<u8>(sub, 0x17u) = 1u;
        fieldAt<u8>(sub, 0x18u) = 1u;
    }

    auto* child = vcallGetCurrentChild();
    if (has_active_child) {
        if (static_cast<s32>(fieldAt<be<s32>>(sub, 0x1cu)) >= 4) {
            botw::abi::call<void>(0x02863d04u, this);
            return;
        }
        if (static_cast<f32>(fieldAt<be<f32>>(this, 0x3cu)) > zero) {
            fieldAt<u8>(sub, 0x17u) = 1u;
            botw::abi::call<void>(0x03125264u, reinterpret_cast<u8*>(this) + 0x38u);
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x3cu)) > zero)) {
                fieldAt<u8>(this, 0x6cu) = 1u;
                botw::abi::call<void>(0x02863ee0u, this);
                return;
            }
        }
        if (fieldAt<u8>(this, 0x6cu) != 0u) {
            botw::abi::call<void>(0x02863ee0u, this);
            return;
        }
        botw::abi::call<void>(0x02863d38u, this);
        if (fieldAt<u8>(this, 0x6cu) != 0u && has_active_child) {
            botw::abi::call<void>(0x02863ee0u, this);
            return;
        }
    }

    if (fieldAt<u8>(this, 0x71u) != 0u) {
        if (is_child(botw::global_ptr_at<const char, 0x10149014u>()) != 1u) {
            botw::abi::call<void>(0x02863fdcu, this);
            return;
        }
        fieldAt<u8>(this, 0x71u) = 0u;
    }

    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (is_child(botw::global_ptr_at<const char, 0x10148ff8u>()) != 1u)
            botw::abi::call<void>(0x028639a4u, this);
    } else if (aiIsChildChangeable(child)) {
        if (has_active_child && is_child(botw::global_ptr_at<const char, 0x10149014u>()) == 0u)
            botw::abi::call<void>(0x028639a4u, this);
    }

    if (fieldAt<u8>(this, 0x72u) != 0u) {
        if (is_child(botw::global_ptr_at<const char, 0x10149014u>()) == 0u) {
            fieldAt<u8>(this, 0x72u) = 0u;
            return;
        }
        botw::GuestLocal<WaterActorAccess> player_access{};
        if (botw::abi::call<u32>(0x02d41c94u, player_access.ptr()) != 0u &&
            botw::abi::call<u32>(0x02d3da10u, player_access.ptr()) != 0u) {
            const auto* player_mtx = botw::abi::call<const u8*>(0x030e3a9cu, player_access.ptr());
            botw::GuestLocal<sead::Vector3f> player_pos{};
            player_pos->x = fieldAt<be<f32>>(player_mtx, 0x0cu);
            player_pos->y = fieldAt<be<f32>>(player_mtx, 0x1cu);
            player_pos->z = fieldAt<be<f32>>(player_mtx, 0x2cu);

            const auto* actor = rawPtr(mActor);
            const f32 dx =
                static_cast<f32>(player_pos->x) - static_cast<f32>(fieldAt<be<f32>>(actor, 0x204u));
            const f32 dz =
                static_cast<f32>(player_pos->z) - static_cast<f32>(fieldAt<be<f32>>(actor, 0x224u));

            const f32 zero_vel = static_cast<f32>(botw::global_at<be<f32>, 0x10148f4cu>());
            const f32 half_c = static_cast<f32>(botw::global_at<be<f32>, 0x10148fccu>());
            const f32 three_c = static_cast<f32>(botw::global_at<be<f32>, 0x10148fd0u>());
            const f32 scale_c = static_cast<f32>(botw::global_at<be<f32>, 0x10148fd4u>());
            const f32 vel_y_val = static_cast<f32>(botw::global_at<be<f32>, 0x10148fd8u>());
            const f32 dist_thresh = static_cast<f32>(botw::global_at<be<f32>, 0x10148fdcu>());

            botw::GuestLocal<sead::Vector3f> vel{};
            vel->x = dx;
            vel->y = zero_vel;
            vel->z = dz;
            f32 xz_dist = std::fmaf(dx, dx, dz * dz);
            if (xz_dist > zero_vel) {
                const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(xz_dist)));
                const f32 est_sq = static_cast<f32>(est * est);
                const f32 corr =
                    static_cast<f32>(-std::fma(static_cast<f64>(est_sq), static_cast<f64>(xz_dist),
                                               -static_cast<f64>(three_c)));
                const f32 inv = corr * (est * half_c);
                vel->x = dx * inv;
                vel->y = zero_vel * inv;
                vel->z = dz * inv;
                xz_dist *= inv;
            }
            if (xz_dist < dist_thresh) {
                vel->x = zero_vel;
                vel->y = vel_y_val;
                vel->z = zero_vel;
            } else {
                const f32 vx = static_cast<f32>(vel->x);
                const f32 vy = static_cast<f32>(vel->y);
                const f32 vz = static_cast<f32>(vel->z);
                const f32 sq_len = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
                if (sq_len > zero_vel) {
                    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(sq_len)));
                    const f32 est_sq = static_cast<f32>(est * est);
                    const f32 half_scaled = (est * scale_c) * half_c;
                    const f32 corr = static_cast<f32>(-std::fma(static_cast<f64>(est_sq),
                                                                static_cast<f64>(sq_len),
                                                                -static_cast<f64>(three_c)));
                    const f32 scaled_inv = corr * half_scaled;
                    vel->x = vx * scaled_inv;
                    vel->y = vy * scaled_inv;
                    vel->z = vz * scaled_inv;
                }
                vel->y = vel_y_val;
            }
            botw::abi::call<void>(0x030e8b3cu, player_access.ptr(), vel.ptr(), player_pos.ptr(),
                                  c_fc8);
        }
        botw::abi::call<void>(0x031f9d70u, player_access.ptr(), 2u);
    }
}

BOTW_EXPORT(0x02864c30, &RemainsWaterBattleRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028638f4, &RemainsWaterBattleRoot::init_);
BOTW_EXPORT(0x02863ff8, &RemainsWaterBattleRoot::calc_);
BOTW_EXPORT(0x02864688, &RemainsWaterBattleRoot::loadParams_);
BOTW_EXPORT(0x0286477c, &RemainsWaterBattleRoot::handleMessage_);

} // namespace uking::ai
