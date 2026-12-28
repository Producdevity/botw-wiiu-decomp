// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoTurnToActor.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include <math/seadVector.h>

namespace uking::action {

namespace {

inline f32 demoTurnInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

} // namespace

bool DemoTurnToActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e88u, 0x10487e84u, 0x10030c9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e80u, 0x10487e7cu, 0x10030c7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e78u, 0x10487e74u, 0x10030c6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10030c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10030c4cu>>(type);
}

bool DemoTurnToActor::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x03117f84u, this, heap);
}

void DemoTurnToActor::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x03117f88u, this, params);
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u8>(this, 0xb, static_cast<u8>(detail::readField<u8>(this, 0xb) | 4u));
    botw::abi::call<void>(0x0215ab20u, this, detail::fieldPtr(this, 0x44), &mActorName_d,
                          &mUniqueName_d);

    botw::GuestLocal<std::array<u8, 12>> local_ref{};
    const s32 handle_idx = detail::readField<s32>(this, 0x48);
    if (handle_idx == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_ref.ptr()->data(), nullptr);
    } else {
        const u32 handle_id = detail::readField<u32>(this, 0x44);
        void* lock_ptr = botw::abi::call<void*>(0x0378d87cu, handle_id);
        void* proc = botw::abi::call<void*>(0x0378d8dcu, handle_id, static_cast<u32>(handle_idx),
                                            detail::readField<u8>(this, 0x4c));
        if (proc != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x10030c8cu);
            }
            if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                proc = nullptr;
            botw::abi::call<void>(0x031f9dc0u, local_ref.ptr()->data(), proc);
        }
        if (lock_ptr != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock_ptr);
    }

    if (detail::readField<u32>(local_ref.ptr()->data(), 4) == 0u) {
        botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(actor, 0x1f8),
                              detail::fieldPtr(this, 0x50));
        botw::abi::call<void>(0x031f9d70u, local_ref.ptr()->data(), 2u);
        return;
    }

    const u32 pos_x_bits = detail::readField<u32>(actor, 0x204);
    const u32 pos_y_bits = detail::readField<u32>(actor, 0x214);
    const u32 pos_z_bits = detail::readField<u32>(actor, 0x224);
    const f32 actor_pos_x = std::bit_cast<f32>(pos_x_bits);
    const f32 actor_pos_z = std::bit_cast<f32>(pos_z_bits);

    void* target_mtx = botw::abi::call<void*>(0x030e3a9cu, local_ref.ptr()->data());
    const f32 dx = detail::readField<f32>(target_mtx, 0x0c) - actor_pos_x;
    const f32 dz = detail::readField<f32>(target_mtx, 0x2c) - actor_pos_z;

    const f32 zero = detail::readGlobal<f32>(0x10030cc4u);
    const f32 half = detail::readGlobal<f32>(0x10030cc8u);
    const f32 three = detail::readGlobal<f32>(0x10030cccu);

    botw::GuestLocal<sead::Vector3f> dir;
    dir->x = dx;
    dir->y = zero;
    dir->z = dz;
    const f32 dir_sq = std::fmaf(dx, dx, dz * dz);
    if (dir_sq > zero) {
        const f32 inv_len = demoTurnInvSqrt(dir_sq, half, three);
        dir->x = dx * inv_len;
        dir->y = zero * inv_len;
        dir->z = dz * inv_len;
    }

    const f32 dir_x = dir->x;
    const f32 dir_y = dir->y;
    const f32 dir_z = dir->z;
    if (std::isnan(dir_x) || std::isnan(dir_y) || std::isnan(dir_z) ||
        (dir_x == zero && dir_y == zero && dir_z == zero)) {
        detail::writeField<u32>(dir.ptr(), 0x0, detail::readField<u32>(actor, 0x200));
        detail::writeField<u32>(dir.ptr(), 0x4, detail::readField<u32>(actor, 0x210));
        detail::writeField<u32>(dir.ptr(), 0x8, detail::readField<u32>(actor, 0x220));
    }

    botw::GuestLocal<sead::Vector3f> right;
    void* ey = detail::globalPtr(0x10549de8u);
    botw::abi::call<void>(0x03c6fc8cu, ey, dir.ptr(), right.ptr());

    const f32 rx = right->x;
    const f32 ry = right->y;
    const f32 rz = right->z;
    const f32 right_sq = std::fmaf(rz, rz, std::fmaf(rx, rx, ry * ry));
    if (right_sq > zero) {
        const f32 inv_len = demoTurnInvSqrt(right_sq, half, three);
        right->x = rx * inv_len;
        right->y = ry * inv_len;
        right->z = rz * inv_len;
    }

    detail::writeField<u32>(this, 0x50, detail::readField<u32>(right.ptr(), 0x0));
    detail::writeField<u32>(this, 0x54, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(this, 0x58, detail::readField<u32>(dir.ptr(), 0x0));
    detail::writeField<u32>(this, 0x5c, pos_x_bits);
    detail::writeField<u32>(this, 0x60, detail::readField<u32>(right.ptr(), 0x4));
    detail::writeField<u32>(this, 0x64, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<u32>(this, 0x68, detail::readField<u32>(dir.ptr(), 0x4));
    detail::writeField<u32>(this, 0x6c, pos_y_bits);
    detail::writeField<u32>(this, 0x70, detail::readField<u32>(right.ptr(), 0x8));
    detail::writeField<u32>(this, 0x74, detail::readGlobal<u32>(0x10549df0u));
    detail::writeField<u32>(this, 0x78, detail::readField<u32>(dir.ptr(), 0x8));
    detail::writeField<u32>(this, 0x7c, pos_z_bits);

    if (void* sub = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::GuestLocal<sead::Vector3f> forward;
        detail::writeField<u32>(forward.ptr(), 0x0, detail::readField<u32>(this, 0x58));
        detail::writeField<u32>(forward.ptr(), 0x4, detail::readField<u32>(this, 0x68));
        detail::writeField<u32>(forward.ptr(), 0x8, detail::readField<u32>(this, 0x78));
        botw::abi::call<void>(0x0344a29cu, sub, forward.ptr());
        botw::abi::call<void>(0x0344b964u, sub, detail::fieldPtr(this, 0x50));
    } else {
        void* cur_actor = detail::ptrOf(mActor);
        if (void* sub_f4 = detail::readPtr(cur_actor, 0xf4)) {
            botw::abi::call<void>(0x03486cd4u, sub_f4, detail::fieldPtr(this, 0x50), 1u);
        } else {
            botw::abi::call<void>(0x03798598u, cur_actor, detail::fieldPtr(this, 0x50));
        }
    }

    botw::abi::call<void>(0x031f9d70u, local_ref.ptr()->data(), 2u);
}
void DemoTurnToActor::calc_() { botw::abi::tail_call<void>(0x03117ff4u, this); }
void DemoTurnToActor::leave_() { botw::abi::tail_call<void>(0x03117ff8u, this); }

void DemoTurnToActor::loadParams_() {
    botw::abi::call<void>(0x03118038u, this);
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

BOTW_EXPORT(0x0215ab1c, &DemoTurnToActor::init_);
BOTW_EXPORT(0x0215acac, &DemoTurnToActor::enter_);
BOTW_EXPORT(0x0215b0ec, &DemoTurnToActor::calc_);
BOTW_EXPORT(0x0215b0f0, &DemoTurnToActor::leave_);
BOTW_EXPORT(0x0215b0f4, &DemoTurnToActor::loadParams_);
BOTW_EXPORT(0x0215b748, &DemoTurnToActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
