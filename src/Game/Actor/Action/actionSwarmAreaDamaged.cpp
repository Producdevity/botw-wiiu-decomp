// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmAreaDamaged.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

inline u32 setFloatSignBit(u32 bits) { return bits | 0x80000000u; }
inline u32 clearFloatSignBit(u32 bits) { return bits & 0x7fffffffu; }

} // namespace

bool SwarmAreaDamaged::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa2cu, 0x1048aa28u, 0x100ab5b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa24u, 0x1048aa20u, 0x100ab5a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ab590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ab580u>>(type);
}

bool SwarmAreaDamaged::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02407aa8u, this, heap);
}

void SwarmAreaDamaged::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02407ab0u, this, params);
    if (detail::vcallAt<u32>(this, 0xc, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0xc, 0x24) != 0u) {
        return;
    }

    void* actor = detail::ptrOf(mActor);
    u8* dmg_comp = botw::abi::call<u8*>(0x02b62bc8u, actor);
    const f32 zero_val = detail::readGlobal<f32>(0x100ab5d4u);
    const u32 zero_bits = detail::readGlobal<u32>(0x100ab5d4u);

    if (dmg_comp != nullptr) {
        u8* attacker_link = detail::vcallAt<u8*>(dmg_comp, 0x1c, 0x12c);
        botw::GuestLocal<std::array<be<u8>, 12>> target_link;
        (*target_link)[0] = 0u;
        detail::writeField<u32>(target_link.ptr(), 0x4, 0u);
        (*target_link)[8] = 0u;

        if (detail::readField<s32>(attacker_link, 0x4) == -1) {
            botw::abi::call<void>(0x031f9dc0u, target_link.ptr(), nullptr);
        } else {
            const u32 lock =
                botw::abi::call<u32>(0x0378d87cu, detail::readField<u32>(attacker_link, 0x0));
            u8* proc = botw::abi::call<u8*>(0x0378d8dcu, detail::readField<u32>(attacker_link, 0x0),
                                            detail::readField<u32>(attacker_link, 0x4),
                                            detail::readField<u8>(attacker_link, 0x8));
            if (proc != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x100ab5c0u);
                }
                if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr<u8>(0x10485cdcu)) ==
                    0u) {
                    proc = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, target_link.ptr(), proc);
            }
            if (lock != 0u) {
                botw::abi::call<void>(0x030bb69cu, lock);
            }
        }

        u8* target_mtx = botw::abi::call<u8*>(0x030e3a9cu, target_link.ptr());
        botw::GuestLocal<sead::Vector3f> target_pos;
        detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readField<u32>(target_mtx, 0x0c));
        detail::writeField<u32>(target_pos.ptr(), 0x4, detail::readField<u32>(target_mtx, 0x1c));
        detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readField<u32>(target_mtx, 0x2c));

        s32 kill_rem = static_cast<s32>(*detail::ptrOf(mDeadSubActorMax_s));
        if (kill_rem > 0) {
            const f32 max_dist = detail::readGlobal<f32>(0x100ab5d8u);
            while (kill_rem != 0) {
                u8* sub = botw::abi::call<u8*>(0x024055ccu, this, actor, target_pos.ptr());
                if (sub == nullptr)
                    break;
                botw::GuestLocal<sead::Vector3f> sub_mtx_pos;
                detail::writeField<u32>(sub_mtx_pos.ptr(), 0x0, detail::readField<u32>(sub, 0x0c));
                detail::writeField<u32>(sub_mtx_pos.ptr(), 0x4, detail::readField<u32>(sub, 0x1c));
                detail::writeField<u32>(sub_mtx_pos.ptr(), 0x8, detail::readField<u32>(sub, 0x2c));
                if (botw::abi::call<f32>(0x03c6fcc8u, sub_mtx_pos.ptr(), target_pos.ptr()) >
                    max_dist) {
                    break;
                }
                botw::abi::call<void>(0x024085b8u, this, sub, 0xffffffffu);
                --kill_rem;
            }
        }

        botw::GuestLocal<sead::Vector3f> vec_bounds;
        botw::GuestLocal<be<u32>> bounds_flag;
        *bounds_flag = 0u;
        botw::abi::call<void>(0x02b5f758u, actor, vec_bounds.ptr(), bounds_flag.ptr());

        botw::GuestLocal<sead::Vector3f> local_origin;
        botw::abi::call<void>(0x03c6fdb4u, detail::fieldPtr<u8>(actor, 0xf34), target_pos.ptr(),
                              local_origin.ptr());

        const f32 min_speed = detail::readGlobal<f32>(0x100ab5dcu);
        const f32 max_speed = detail::readGlobal<f32>(0x100ab5e0u);
        const f32 half_const = detail::readGlobal<f32>(0x100ab5e4u);
        const f32 bound_hi = detail::readGlobal<f32>(0x100ab5e8u);
        const f32 bound_lo = detail::readGlobal<f32>(0x100ab5ecu);
        const f32 one_const = detail::readGlobal<f32>(0x100ab5f0u);

        const s32 sub_count = detail::readField<s32>(actor, 0xe8c);
        for (s32 idx = 0; idx < sub_count; ++idx) {
            const u32 arr_count = detail::readField<u32>(actor, 0xe8c);
            const u8* buf_ptr = detail::readPtr<u8>(actor, 0xe90);
            const u32 byte_off =
                (static_cast<u32>(idx) < arr_count) ? (static_cast<u32>(idx) * 4u) : 0u;
            u8* sub_actor = detail::readPtr<u8>(buf_ptr, static_cast<s32>(byte_off));
            if (sub_actor == nullptr)
                continue;

            botw::GuestLocal<sead::Vector3f> sub_pos;
            botw::abi::call<void>(0x02495dd8u, sub_actor, sub_pos.ptr());

            f32 dx = static_cast<f32>(sub_pos->x) - static_cast<f32>(local_origin->x);
            f32 dy = static_cast<f32>(sub_pos->y) - static_cast<f32>(local_origin->y);
            f32 dz = static_cast<f32>(sub_pos->z) - static_cast<f32>(local_origin->z);
            f32 len = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
            if (len > zero_val) {
                const f32 three_const = detail::readGlobal<f32>(0x100ab5f4u);
                const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(len)));
                const f32 inv = -std::fmaf(est * est, len, -three_const) * (est * half_const);
                dx *= inv;
                dy *= inv;
                dz *= inv;
                len *= inv;
            }

            std::array<u32, 3> vel_bits{
                detail::readField<u32>(sub_actor, 0x58),
                detail::readField<u32>(sub_actor, 0x5c),
                detail::readField<u32>(sub_actor, 0x60),
            };

            if (len < min_speed) {
                vel_bits[0] =
                    std::bit_cast<u32>(std::bit_cast<f32>(vel_bits[0]) + (dx * min_speed));
                vel_bits[1] =
                    std::bit_cast<u32>(std::bit_cast<f32>(vel_bits[1]) + (dy * min_speed));
                vel_bits[2] =
                    std::bit_cast<u32>(std::bit_cast<f32>(vel_bits[2]) + (dz * min_speed));
            } else if (len < max_speed) {
                const u32 r =
                    botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr<u8>(0x1046c948u));
                const f32 rand_f = std::bit_cast<f32>((r >> 9u) | 0x3f800000u) - one_const;
                const f32 impulse = std::fmaf(rand_f, half_const, max_speed - len);
                vel_bits[0] = std::bit_cast<u32>(std::bit_cast<f32>(vel_bits[0]) + (dx * impulse));
                vel_bits[1] = std::bit_cast<u32>(std::bit_cast<f32>(vel_bits[1]) + (dy * impulse));
                vel_bits[2] = std::bit_cast<u32>(std::bit_cast<f32>(vel_bits[2]) + (dz * impulse));
            }

            if (static_cast<u32>(*bounds_flag) != 0u) {
                const f32 bx = static_cast<f32>(vec_bounds->x);
                if (bx < bound_lo) {
                    vel_bits[0] = setFloatSignBit(vel_bits[0]);
                } else if (bx > bound_hi) {
                    vel_bits[0] = clearFloatSignBit(vel_bits[0]);
                }

                const f32 by = static_cast<f32>(vec_bounds->y);
                if (by < bound_lo) {
                    vel_bits[1] = setFloatSignBit(vel_bits[1]);
                } else if (by > bound_hi) {
                    vel_bits[1] = clearFloatSignBit(vel_bits[1]);
                }
            }

            detail::writeField<u32>(sub_actor, 0x64, vel_bits[0]);
            detail::writeField<u32>(sub_actor, 0x68, vel_bits[1]);
            detail::writeField<u32>(sub_actor, 0x6c, vel_bits[2]);
        }

        botw::abi::call<void>(0x031f9d70u, target_link.ptr(), 2u);
    }

    u8* sub_30c = detail::vcallAt<u8*>(actor, 0xe8, 0x30c);
    if (sub_30c != nullptr) {
        detail::writeField<u32>(sub_30c, 0x114, zero_bits);
    }

    u8* phys = botw::abi::call<u8*>(0x037966a8u, actor);
    if (phys != nullptr) {
        botw::GuestLocal<sead::Vector3f> up_dir;
        up_dir->x = -detail::readGlobal<f32>(0x10549de8u);
        up_dir->y = -detail::readGlobal<f32>(0x10549decu);
        up_dir->z = -detail::readGlobal<f32>(0x10549df0u);
        botw::abi::call<void>(0x02b73c60u, phys, up_dir.ptr(),
                              detail::readGlobal<f32>(0x100ab5f8u));
    }
}

void SwarmAreaDamaged::loadParams_() {
    botw::abi::call<void>(0x0240840cu, this);
    getStaticParam(&mDeadSubActorMax_s, "DeadSubActorMax");
}

void SwarmAreaDamaged::leave_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c);
    if (res_1 == 0) {
        botw::abi::call<void>(0x02408408u, this);
        return;
    }
    detail::writeField<f32>(detail::globalPtr(res_1), 0x114, 1.0f);
    botw::abi::call<void>(0x02408408u, this);
}

BOTW_EXPORT(0x024056cc, &SwarmAreaDamaged::enter_);
BOTW_EXPORT(0x02405dc8, &SwarmAreaDamaged::leave_);
BOTW_EXPORT(0x02405e20, &SwarmAreaDamaged::loadParams_);
BOTW_EXPORT(0x024055c8, &SwarmAreaDamaged::init_);
BOTW_EXPORT(0x02405574, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02407a34u>);
BOTW_EXPORT(0x02406194, &SwarmAreaDamaged::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02405508, &constructActionWithPad<SwarmAreaDamaged, 0x100ab610u, 0x0240794cu, 0xd0u>);

} // namespace uking::action
