// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStopInAir.h"

#include <array>
#include <bit>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

void PlayerStopInAir::loadParams_() { getDynamicParam(&mNoFixed_d, "NoFixed"); }

bool PlayerStopInAir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490050u, 0x104910ecu, 0x101d9a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d9a80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d9a60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d9a50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d9a40u>>(type);
}

bool PlayerStopInAir::isChangeable() const { return true; }

void PlayerStopInAir::enter_(ksys::act::ai::InlineParamPack* params) {
    void* player = detail::ptrOf(mActor);
    detail::writeField<u8>(player, 0x12a8, detail::vcallAt<u8>(player, 0xe8, 0x614));

    player = detail::ptrOf(mActor);
    if (detail::readField<u8>(player, 0x12a8) != 0u && detail::readField<u8>(player, 0x901) != 0u) {
        auto* child_proc = botw::abi::call<ksys::act::Actor*>(0x0378af4cu, player);
        if (dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101d9a70u>(child_proc) != nullptr &&
            botw::abi::call<u32>(0x03394870u, child_proc, 0x9d19a4c4u) != 0u) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);
        }
    }

    player = detail::ptrOf(mActor);
    const u32 flags8e0 = detail::readField<u32>(player, 0x8e0);
    const u32 bit17 = (flags8e0 >> 17) & 1u;
    const u32 bit23 = (flags8e0 >> 23) & 1u;

    PlayerAction::enter_(params);

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 0x800u);
    if (bit17 != 0u) {
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 0x20000u);
    }
    if (bit23 != 0u) {
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 0x800000u);
        if (botw::abi::call<u32>(0x02d955e8u, detail::ptrOf(mActor)) != 0u) {
            player = detail::ptrOf(mActor);
            if (((detail::readField<u32>(player, 0x83c) >> 3) & 1u) == 0u) {
                botw::abi::call<void>(0x02d98a3cu, player);
            }
        }
    }

    player = detail::ptrOf(mActor);
    void* phys = botw::abi::call<void*>(0x037966a8u, player);
    const u32 zero_bits = detail::readGlobal<u32>(0x101d9aa0u);
    const f32 zero_f = std::bit_cast<f32>(zero_bits);
    if (phys != nullptr) {
        botw::GuestLocal<std::array<be<u32>, 3>> vel;
        botw::abi::call<void>(0x0344a890u, phys, vel.ptr());
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x12c8, static_cast<u32>((*vel)[0]));
        detail::writeField<u32>(player, 0x12cc, static_cast<u32>((*vel)[1]));
        detail::writeField<u32>(player, 0x12d0, static_cast<u32>((*vel)[2]));
        botw::abi::call<void>(0x0344a37cu, phys, zero_f);
        botw::abi::call<void>(0x0344ae90u, phys, detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x0344afc8u, phys, detail::globalPtr(0x10549dd0u));
        if (!detail::readBool(*mNoFixed_d)) {
            botw::abi::call<void>(0x0344f3d8u, phys, 1u, 0xffffffffu);
        }
        botw::GuestLocal<be<u32>> mode(3u);
        botw::abi::call<void>(0x0344a898u, phys, mode.ptr());
    }

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1ae4, zero_bits);
    detail::writeField<u32>(player, 0x1ae8, zero_bits);

    player = detail::ptrOf(mActor);
    if (detail::readField<u8>(player, 0x12a8) != 0u) {
        detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x8000u);
        auto* linked_proc = botw::abi::call<ksys::act::Actor*>(
            0x0378de50u, detail::fieldPtr(detail::ptrOf(mActor), 0x234c), 0u, 0u);
        if (dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101d9a70u>(linked_proc) != nullptr) {
            static_cast<ksys::act::BaseProc*>(static_cast<void*>(linked_proc))->wakeUp(0u);
            botw::GuestLocal<be<u32>> msg_type(0x08000024u);
            botw::abi::call<void>(0x030e9a28u, this, detail::readPtr(linked_proc, 0x3d8),
                                  msg_type.ptr(), 0u);
        }
    }

    auto try_apply_as = [&](u32 slot0, u32 slot1) {
        botw::GuestLocal<std::array<be<u32>, 2>> check_pair;
        std::memcpy(check_pair.ptr(), detail::globalPtr(0x101d9a30u), 8);
        const u32 res =
            botw::abi::call<u32>(0x03712d8cu, detail::readPtr(detail::ptrOf(mActor), 0x394), slot0,
                                 slot1, check_pair.ptr());
        if (static_cast<u8>(res) == 1u) {
            botw::GuestLocal<std::array<be<u32>, 2>> apply_pair;
            std::memcpy(apply_pair.ptr(), detail::globalPtr(0x101d9a38u), 8);
            botw::abi::call<void>(0x0370e720u, detail::readPtr(detail::ptrOf(mActor), 0x394), slot0,
                                  slot1, apply_pair.ptr(), zero_f);
        }
    };

    try_apply_as(2u, 0u);
    try_apply_as(1u, 1u);
    try_apply_as(0u, 1u);

    void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
    botw::GuestLocal<std::array<be<u32>, 2>> apply_pair_0;
    std::memcpy(apply_pair_0.ptr(), detail::globalPtr(0x101d9a38u), 8);
    botw::abi::call<void>(0x0370e720u, as_ctrl, 0u, 0u, apply_pair_0.ptr(), zero_f);

    botw::GuestLocal<std::array<be<u32>, 2>> apply_pair_1;
    std::memcpy(apply_pair_1.ptr(), detail::globalPtr(0x101d9a38u), 8);
    botw::abi::call<void>(0x0370e720u, as_ctrl, 1u, 0u, apply_pair_1.ptr(), zero_f);
}

void PlayerStopInAir::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x894);
        if ((val_2 & 0x800000u) == 0u) {
            detail::setFinished(this);
            return;
        }
        f32 fval_3 = detail::readGlobal<f32>(0x10549dd0u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12c8, fval_3);
        f32 fval_4 = detail::readGlobal<f32>(0x10549dd4u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12cc, fval_4);
        f32 fval_5 = detail::readGlobal<f32>(0x10549dd8u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12d0, fval_5);
        detail::setFinished(this);
        return;
    } else {
        botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
        u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x894);
        if ((val_6 & 0x800000u) == 0u) {
            detail::setFinished(this);
            return;
        }
        f32 fval_7 = detail::readGlobal<f32>(0x10549dd0u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12c8, fval_7);
        f32 fval_8 = detail::readGlobal<f32>(0x10549dd4u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12cc, fval_8);
        f32 fval_9 = detail::readGlobal<f32>(0x10549dd8u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12d0, fval_9);
        detail::setFinished(this);
        return;
    }
}

BOTW_EXPORT(0x02cddcbc, &PlayerStopInAir::enter_);
BOTW_EXPORT(0x02cde13c, &PlayerStopInAir::calc_);
BOTW_EXPORT(0x02cde4a0, &PlayerStopInAir::loadParams_);

BOTW_EXPORT(0x02cdeab0, &PlayerStopInAir::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdebf0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cdec44, &PlayerStopInAir::isChangeable);

BOTW_EXPORT(0x02cddc50, &constructActionWithPad<PlayerStopInAir, 0x101d9abcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
