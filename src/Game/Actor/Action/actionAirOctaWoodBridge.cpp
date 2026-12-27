// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaWoodBridge.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct BridgeActorRef {
    u8 initialized{0};
    u8 pad1[3]{};
    be<u32> ptr_or_id{0};
    u8 flag{0};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(BridgeActorRef, 0x0c);

f32 calcHorizontalSpeed(const void* vec, f32 zero, f32 half, f32 three) {
    const f32 x = detail::readField<f32>(vec, 0x0);
    const f32 z = detail::readField<f32>(vec, 0x8);
    const f32 sq = std::fmaf(x, x, z * z);
    if (sq > zero) {
        const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(sq)));
        const f32 inv_len = -std::fmaf(est * est, sq, -three) * (est * half);
        return inv_len * sq;
    }
    return zero * sq;
}

} // namespace

bool AirOctaWoodBridge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487310u, 0x1048730cu, 0x10015f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10015f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10015f40u>>(type);
}

bool AirOctaWoodBridge::init_(sead::Heap* heap) {
    (void)heap;
    u16 val_1 = detail::readField<u16>(detail::ptrOf(mActor), 0x4a6);
    detail::writeField<u16>(detail::ptrOf(mActor), 0x4a6, static_cast<u16>((val_1 | 2u)));
    return true;
}

void AirOctaWoodBridge::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        botw::abi::call<void>(0x020bcbd0u, this);
        return;
    }
    detail::writePtr(detail::globalPtr(val_1), 0x60, detail::fieldPtr(this, 0x10));
    botw::abi::call<void>(0x0348d10cu, val_1, 1u);
    botw::abi::call<void>(0x0348d300u, val_1, 1u);
    botw::abi::call<void>(0x0348d05cu, val_1, 0.0f);
    botw::abi::call<void>(0x020bcbd0u, this);
}

void AirOctaWoodBridge::calc_() {
    if (detail::readField<u8>(this, 0x5c) != 0u) {
        return;
    }

    const f32 zero = detail::readGlobal<f32>(0x10016008u);
    const f32 timer = detail::readField<f32>(this, 0x58);
    if (timer > zero) {
        void* mgr = detail::readGlobalPtr<void>(0x1047c258u);
        const u32 core_id = botw::abi::call<u32>(0x020077c4u);
        const u32 idx = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
        void* slot = detail::fieldPtr(mgr, 0xd8 + (idx < 3u ? static_cast<s32>(idx * 4u) : 0));
        const f32 dt = detail::readField<f32>(detail::readPtr<void>(slot, 0x0), 0x0);
        const f32 remaining = detail::readField<f32>(this, 0x58) - dt;
        detail::writeField<f32>(this, 0x58, remaining);
        if (remaining > zero) {
            return;
        }
    }

    void* actor = detail::ptrOf(mActor);
    void* body = detail::readPtr<void>(actor, 0xf4);
    if (body == nullptr) {
        return;
    }

    botw::GuestLocal<sead::Vector3f> vel{};
    botw::abi::call<void>(0x03488b40u, vel.ptr(), body);
    const f32 half = detail::readGlobal<f32>(0x1001600cu);
    const f32 three = detail::readGlobal<f32>(0x10016010u);
    const f32 horiz_speed = calcHorizontalSpeed(vel.ptr(), zero, half, three);
    botw::abi::call<void>(0x03488b40u, vel.ptr(), body);
    const f32 vel_y = vel->y;
    botw::abi::call<void>(0x03488be0u, vel.ptr(), body);
    botw::abi::call<void>(0x03c6fcf0u, vel.ptr());

    f32 max_other_speed = zero;
    s32 count = detail::readField<s32>(this, 0x24);
    if (count > 0) {
        s32 idx = 0;
        s32 byte_off = 0;
        do {
            botw::GuestLocal<BridgeActorRef> actor_ref{};
            const u32 cur_count = detail::readField<u32>(this, 0x24);
            void* link = nullptr;
            if (static_cast<u32>(idx) < cur_count) {
                link = detail::readPtr<void>(detail::readPtr<void>(this, 0x2c), byte_off);
            }
            const s32 link_id = detail::readField<s32>(link, 0x4);
            if (link_id == -1) {
                botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
            } else {
                const u32 cs = botw::abi::call<u32>(0x0378d87cu, detail::readField<u32>(link, 0x0));
                const u8 acquired = detail::readField<u8>(link, 0x8);
                void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::readField<u32>(link, 0x0),
                                                    detail::readField<s32>(link, 0x4), acquired);
                u32 has_ref = 0u;
                if (proc != nullptr) {
                    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                        detail::writeGlobal<u32>(0x10485cd8u, 1u);
                        detail::writeGlobal<u32>(0x10485cdcu, 0x10015f90u);
                    }
                    if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) ==
                        0u) {
                        proc = nullptr;
                    }
                    has_ref = botw::abi::call<u32>(0x031f9dc0u, actor_ref.ptr(), proc);
                }
                if (cs != 0u) {
                    botw::abi::call<void>(0x030bb69cu, cs);
                }
                if (has_ref != 0u) {
                    void* other_vel = botw::abi::call<void*>(0x030e4334u, actor_ref.ptr());
                    const f32 other_speed = calcHorizontalSpeed(other_vel, zero, half, three);
                    botw::abi::call<void*>(0x030e4334u, actor_ref.ptr());
                    void* other_ang_vel = botw::abi::call<void*>(0x030e440cu, actor_ref.ptr());
                    botw::abi::call<void>(0x03c6fcf0u, other_ang_vel);
                    if (other_speed > max_other_speed) {
                        max_other_speed = other_speed;
                    }
                }
                botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
            }
            count = detail::readField<s32>(this, 0x24);
            ++idx;
            byte_off += 4;
        } while (idx < count);
    }

    const bool triggered =
        !(detail::readField<f32>(this, 0x20) < detail::readGlobal<f32>(0x10462ffcu)) ||
        !(horiz_speed < detail::readGlobal<f32>(0x10463000u)) ||
        !(std::fabs(vel_y) < detail::readGlobal<f32>(0x10463004u)) ||
        !(max_other_speed < detail::readGlobal<f32>(0x10463008u)) ||
        botw::abi::call<u32>(0x020bcd7cu, this) != 0u;
    if (!triggered) {
        return;
    }

    void* actor_arr = detail::fieldPtr(detail::ptrOf(mActor), 0x3a4);
    if (actor_arr != nullptr) {
        s32 arr_count = detail::readField<s32>(actor_arr, 0x0);
        if (arr_count > 0) {
            s32 j = 0;
            s32 off = 0;
            do {
                const u32 cur_arr_count = detail::readField<u32>(actor_arr, 0x0);
                void* elem_ptr = detail::readPtr<void>(actor_arr, 0x4);
                if (static_cast<u32>(j) < cur_arr_count) {
                    elem_ptr = detail::fieldPtr(elem_ptr, off);
                }
                void* item = detail::readPtr<void>(elem_ptr, 0x0);
                if (item != nullptr) {
                    botw::abi::call<void>(0x03458474u, item);
                }
                arr_count = detail::readField<s32>(actor_arr, 0x0);
                ++j;
                off += 4;
            } while (j < arr_count);
        }
    }
    detail::writeField<u8>(this, 0x5c, 1u);
}

BOTW_EXPORT(0x020bcbb8, &AirOctaWoodBridge::init_);
BOTW_EXPORT(0x020bcd04, &AirOctaWoodBridge::enter_);
BOTW_EXPORT(0x020bce20, &AirOctaWoodBridge::calc_);
BOTW_EXPORT(0x020bd398, &AirOctaWoodBridge::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
