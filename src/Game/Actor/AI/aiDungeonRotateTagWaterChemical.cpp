// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDungeonRotateTagWaterChemical.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

f32 invSqrtWaterChemical(f32 x, u32 half_addr, u32 three_addr) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_f = static_cast<f32>(est);
    const f32 half_est = est_f * detail::readGlobal<f32>(half_addr);
    return -std::fmaf(est_f * est_f, x, -detail::readGlobal<f32>(three_addr)) * half_est;
}

} // namespace

bool DungeonRotateTagWaterChemical::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bbc4u, 0x1048bbc0u, 0x100e6aacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e6a9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e6a8cu>>(type);
}

bool DungeonRotateTagWaterChemical::init_(sead::Heap* heap) { return true; }

void DungeonRotateTagWaterChemical::calc_() {
    void* actor = detail::ptrOf(mActor);
    ActionBase* child = vcallGetCurrentChild();
    void* contact = botw::abi::call<void*>(0x03799d7cu, actor, 0u);

    if (contact != nullptr) {
        const void* contact_sub = detail::readPtr(contact, 0x5c);
        const u32 zero_bits = detail::readGlobal<u32>(0x100e6adcu);
        const f32 zero_f = std::bit_cast<f32>(zero_bits);

        if (detail::readField<f32>(contact_sub, 0x74) > zero_f) {
            const be<u32> zero_be(zero_bits);
            std::memcpy(&mTimer, &zero_be, sizeof(mTimer));

            const f32 contact_y = detail::readField<f32>(contact_sub, 0x6c);
            const f32 contact_z = detail::readField<f32>(contact_sub, 0x70);

            botw::GuestLocal<std::array<u8, 0x30>> mat_buf{};
            botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(actor, 0x22c), mat_buf.ptr());
            botw::GuestLocal<sead::Vector3f> actor_pos{};
            botw::abi::call<void>(0x0379864cu, actor, actor_pos.ptr());

            const f32 dx = zero_f - zero_f;
            const f32 dy = contact_y - static_cast<f32>(actor_pos->y);
            const f32 dz = contact_z - static_cast<f32>(actor_pos->z);
            const f32 sq_len = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));

            const f32 ref_x = detail::readGlobal<f32>(0x10549df4u);
            const f32 ref_y = detail::readGlobal<f32>(0x10549df8u);
            const f32 ref_z = detail::readGlobal<f32>(0x10549dfcu);

            f32 dot{};
            if (sq_len > zero_f) {
                const f32 inv_len = invSqrtWaterChemical(sq_len, 0x100e6b70u, 0x100e6b74u);
                const f32 nx = dx * inv_len;
                const f32 ny = dy * inv_len;
                const f32 nz = dz * inv_len;
                dot = std::fmaf(nz, ref_z, nx * ref_x + ny * ref_y);
            } else {
                dot = std::fmaf(dz, ref_z, dx * ref_x + dy * ref_y);
            }

            if (dot > zero_f) {
                bool start_cw = false;
                botw::GuestLocal<sead::SafeString> key_cw(
                    sead::SafeString::fromGuestAddr(0x100e6b88u));
                if (botw::abi::call<u32>(0x037b82e8u, this, key_cw.ptr()) != 0u) {
                    if (dot > static_cast<f32>(*detail::ptrOf(mReverseDotTh_s)))
                        start_cw = true;
                } else {
                    botw::GuestLocal<sead::SafeString> key_ccw(
                        sead::SafeString::fromGuestAddr(0x100e6b98u));
                    if (botw::abi::call<u32>(0x037b82e8u, this, key_ccw.ptr()) != 1u)
                        start_cw = true;
                }
                if (start_cw) {
                    const f32 speed = botw::abi::call<f32>(0x0258b0ccu, this);
                    botw::abi::call<void>(0x0258b110u, this, speed,
                                          static_cast<f32>(*detail::ptrOf(mRotRadAccel_s)));
                    return;
                }
            } else {
                bool start_ccw = false;
                botw::GuestLocal<sead::SafeString> key_ccw(
                    sead::SafeString::fromGuestAddr(0x100e6b98u));
                if (botw::abi::call<u32>(0x037b82e8u, this, key_ccw.ptr()) != 0u) {
                    if (dot < -static_cast<f32>(*detail::ptrOf(mReverseDotTh_s)))
                        start_ccw = true;
                } else {
                    botw::GuestLocal<sead::SafeString> key_cw(
                        sead::SafeString::fromGuestAddr(0x100e6b88u));
                    if (botw::abi::call<u32>(0x037b82e8u, this, key_cw.ptr()) != 1u)
                        start_ccw = true;
                }
                if (start_ccw) {
                    (void)botw::abi::call<f32>(0x0258b0ccu, this);
                    const f32 speed = botw::abi::call<f32>(0x0258b0ccu, this);
                    botw::abi::call<void>(0x0258b228u, this, speed,
                                          -static_cast<f32>(*detail::ptrOf(mRotRadAccel_s)));
                    return;
                }
            }
        } else {
            const u32 mgr = detail::readGlobal<u32>(0x1047c258u);
            const u32 core_id = botw::abi::call<u32>(0x04005070u);
            const u32 idx = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
            u32 slot_addr = mgr + 0xc0u;
            if (idx < 3u)
                slot_addr += idx * 4u;
            const f32 dt = detail::readGlobal<f32>(detail::readGlobal<u32>(slot_addr));

            const u8 timer_done = static_cast<u8>(
                botw::abi::call<u32>(0x02034490u, &mTimer,
                                     static_cast<f32>(*detail::ptrOf(mSlowDownTimer_s)), dt) &
                0xffu);

            bool should_slow_down = false;
            botw::GuestLocal<sead::SafeString> key_slow(
                sead::SafeString::fromGuestAddr(0x100e6b78u));
            if (botw::abi::call<u32>(0x037b82e8u, this, key_slow.ptr()) == 0u) {
                botw::GuestLocal<sead::SafeString> key_idle(
                    sead::SafeString::fromGuestAddr(0x100e6b80u));
                if (botw::abi::call<u32>(0x037b82e8u, this, key_idle.ptr()) == 0u &&
                    timer_done != 0u) {
                    should_slow_down = true;
                }
            }
            if (should_slow_down) {
                const f32 speed = botw::abi::call<f32>(0x0258b0ccu, this);
                f32 accel = static_cast<f32>(*detail::ptrOf(mSlowDownRotRadAccel_s));
                if (mDirection == 0)
                    accel = -accel;
                botw::abi::call<void>(0x0258b344u, this, speed, accel);
                return;
            }
        }
    }

    if (detail::vcallAt<u32>(child, 0xc, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0xc, 0x24) != 0u) {
        botw::GuestLocal<sead::SafeString> key_idle(sead::SafeString::fromGuestAddr(0x100e6b80u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key_idle.ptr()) != 1u)
            botw::abi::call<void>(0x0258afacu, this);
    }
}

void DungeonRotateTagWaterChemical::leave_() {}

void DungeonRotateTagWaterChemical::loadParams_() {
    getStaticParam(&mSlowDownRotRadAccel_s, "SlowDownRotRadAccel");
    getStaticParam(&mSlowDownTimer_s, "SlowDownTimer");
    getStaticParam(&mRotRadAccel_s, "RotRadAccel");
    getStaticParam(&mReverseDotTh_s, "ReverseDotTh");
}

BOTW_EXPORT(0x0258bb90, &DungeonRotateTagWaterChemical::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0258af50, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0258afa4, &DungeonRotateTagWaterChemical::init_);
BOTW_EXPORT(0x0258b458, &DungeonRotateTagWaterChemical::calc_);
BOTW_EXPORT(0x0258b8f8, &DungeonRotateTagWaterChemical::leave_);
BOTW_EXPORT(0x0258b8fc, &DungeonRotateTagWaterChemical::loadParams_);

} // namespace uking::ai
