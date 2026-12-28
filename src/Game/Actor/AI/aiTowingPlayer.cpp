// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTowingPlayer.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using PlayerActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1016b334u>;

} // namespace

void TowingPlayer::loadParams_() {
    botw::abi::call<void>(0x0293a11cu, this); // uking::ai::Towing::loadParams_
    getStaticParam(&mInterruptDef_s, "InterruptDef");
    getStaticParam(&mCheckPlayerStateDef_s, "CheckPlayerStateDef");
}

bool TowingPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02938264u, this, heap);
}

void TowingPlayer::calc_() {
    botw::GuestLocal<LocalStorage<0xcu>> acc;
    fieldAt<u8>(acc.ptr(), 0u) = 0u;
    fieldAt<be<u32>>(acc.ptr(), 4u) = 0u;
    fieldAt<u8>(acc.ptr(), 8u) = 0u;

    void* global_link = rawPtr(botw::global_at<gptr<void>, 0x10463f38u>());
    if (fieldAt<be<s32>>(global_link, 0x38u) == -1) {
        botw::abi::call<void>(0x031f9dc0u, acc.ptr(), static_cast<void*>(nullptr));
    } else {
        const u32 mgr = static_cast<u32>(fieldAt<be<u32>>(global_link, 0x34u));
        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        void* target = botw::abi::call<void*>(
            0x0378d8dcu, mgr, static_cast<s32>(fieldAt<be<s32>>(global_link, 0x38u)),
            fieldAt<u8>(global_link, 0x3cu));
        if (target != nullptr) {
            target = dynamicCast<PlayerActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, acc.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    if (fieldAt<be<u32>>(acc.ptr(), 4u) == 0u) {
        botw::abi::call<void>(0x029384a4u, this);
        botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
        return;
    }

    void* state_obj = botw::abi::call<void*>(0x03798754u, rawPtr(mActor));
    const u32 zero_bits = static_cast<u32>(botw::global_at<be<u32>, 0x1016b3a0u>());
    const f32 threshold_b = static_cast<f32>(botw::global_at<be<f32>, 0x1016b3acu>());
    bool run_update = false;

    if (state_obj != nullptr && botw::abi::call<u32>(0x0370f0d8u, state_obj, 0x42u, 10u) != 0u) {
        botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0xe8u);
        if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0xe8u)) > threshold_b) &&
            fieldAt<u8>(this, 0x5du) == 0u) {
            void* link = botw::abi::call<void*>(0x02b62ba8u);
            botw::abi::call<void>(0x02b38a6cu, reinterpret_cast<u8*>(this) + 0xa0u, link, 1u);
            fieldAt<u8>(this, 0x5du) = 1u;
        }
    } else {
        const u32 interrupt_def = static_cast<u32>(fieldAt<be<u32>>(rawPtr(mInterruptDef_s), 0u));
        fieldAt<be<u32>>(this, 0xf0u) = zero_bits;
        fieldAt<be<u32>>(this, 0xecu) = interrupt_def;
        fieldAt<be<u32>>(this, 0xe8u) = interrupt_def;
    }

    if (static_cast<f32>(fieldAt<be<f32>>(this, 0xdcu)) > threshold_b) {
        botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0xdcu);
        run_update = static_cast<f32>(fieldAt<be<f32>>(this, 0xdcu)) > threshold_b;
    }

    if (!run_update) {
        if (botw::abi::call<u32>(0x02d3e344u, acc.ptr()) != 0u) {
            run_update = (fieldAt<u8>(this, 0x5du) == 0u);
        } else {
            if (fieldAt<u8>(this, 0x5du) == 0u)
                fieldAt<u8>(this, 0x5du) = 1u;
            const u32 reset_bits = static_cast<u32>(botw::global_at<be<u32>, 0x1016b39cu>());
            fieldAt<be<u32>>(this, 0x30u) = reset_bits;
            fieldAt<be<u32>>(this, 0x34u) = reset_bits;
            botw::abi::call<void>(0x029384a4u, this);
            botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
            return;
        }
    }

    if (!run_update || fieldAt<u8>(this, 0x5du) != 0u) {
        const u32 reset_bits = static_cast<u32>(botw::global_at<be<u32>, 0x1016b39cu>());
        fieldAt<be<u32>>(this, 0x34u) = reset_bits;
        fieldAt<be<u32>>(this, 0x30u) = reset_bits;
        botw::abi::call<void>(0x029384a4u, this);
        botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
        return;
    }

    void* global_obj = botw::abi::call<void*>(0x037d97e4u);
    if (botw::abi::call<u32>(0x02d3e344u, acc.ptr()) != 0u) {
        fieldAt<be<u32>>(this, 0x30u) = fieldAt<be<u32>>(global_obj, 0x118u);
        fieldAt<be<u32>>(this, 0x34u) = fieldAt<be<u32>>(global_obj, 0x11cu);
    }

    botw::GuestLocal<be<f32>> dist_val;
    fieldAt<be<u32>>(dist_val.ptr(), 0u) =
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(this, 0x80u)), 0u);
    botw::GuestLocal<be<u32>> state_out(0u);
    botw::abi::call<void>(0x0293a290u, this, dist_val.ptr(), state_out.ptr());

    const u32 st = static_cast<u32>(*state_out.ptr());
    const f32 dist = static_cast<f32>(*dist_val.ptr());
    const f32 c_b0 = static_cast<f32>(botw::global_at<be<f32>, 0x1016b3b0u>());
    const f32 c_b4 = static_cast<f32>(botw::global_at<be<f32>, 0x1016b3b4u>());
    const f32 c_b8 = static_cast<f32>(botw::global_at<be<f32>, 0x1016b3b8u>());
    const f32 c_c4 = static_cast<f32>(botw::global_at<be<f32>, 0x1016b3c4u>());
    const f32 param80 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(this, 0x80u)), 0u));

    if (st == 1u) {
        const f32 cur30 = static_cast<f32>(fieldAt<be<f32>>(this, 0x30u));
        if ((!(c_b4 > cur30) && !(cur30 > c_b8)) || !(dist > c_b0))
            fieldAt<be<u32>>(this, 0x30u) = botw::global_at<be<u32>, 0x1016b3c0u>();
        if (!(dist > c_c4))
            fieldAt<be<u32>>(this, 0x34u) = zero_bits;
    } else if (st == 2u) {
        const f32 cur30 = static_cast<f32>(fieldAt<be<f32>>(this, 0x30u));
        if ((!(c_b4 > cur30) && !(cur30 > c_b8)) || !(dist > c_b0))
            fieldAt<be<u32>>(this, 0x30u) = botw::global_at<be<u32>, 0x1016b3bcu>();
        if (!(dist > c_c4))
            fieldAt<be<u32>>(this, 0x34u) = zero_bits;
    }

    if (dist < param80) {
        fieldAt<be<u32>>(this, 0x34u) = zero_bits;
        fieldAt<be<s32>>(this, 0x20u) = (dist > c_b0) ? 4 : 5;
    } else if ((static_cast<u32>(fieldAt<be<u32>>(global_obj, 0u)) & 1u) != 0u &&
               botw::abi::call<u32>(0x02939fe8u, this) != 0u) {
        fieldAt<be<s32>>(this, 0x20u) = 1;
    } else if (static_cast<f32>(fieldAt<be<f32>>(this, 0x34u)) <
               static_cast<f32>(botw::global_at<be<f32>, 0x1016b3c8u>())) {
        fieldAt<be<s32>>(this, 0x20u) = 4;
    } else {
        const s32 mode = static_cast<s32>(fieldAt<be<s32>>(this, 0x20u));
        if (mode == 4) {
            fieldAt<be<s32>>(this, 0x20u) =
                (static_cast<f32>(fieldAt<be<f32>>(this, 0x24u)) >
                 static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(this, 0x74u)), 0u)))
                    ? 3
                    : 0;
        } else if (mode == 5) {
            fieldAt<be<s32>>(this, 0x20u) = 0;
        }
    }

    botw::abi::call<void>(0x0293ae60u, this);
    botw::abi::call<void>(0x0293afc0u, this);
    botw::abi::call<void>(0x029384a4u, this);
    botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
}

bool TowingPlayer::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0a0u, 0x1048e0a4u, 0x1016b35cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048e09cu, 0x1048e098u, 0x1016b324u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016b314u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016b304u>>(type);
}

BOTW_EXPORT(0x0293b8a0, &TowingPlayer::loadParams_);

BOTW_EXPORT(0x0293ad6c, &TowingPlayer::init_);
BOTW_EXPORT(0x0293b33c, &TowingPlayer::calc_);
BOTW_EXPORT(0x0293bbc4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0293bc0c, &TowingPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
