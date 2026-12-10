// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabStand.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGrabStand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff14u, 0x10490fb4u, 0x101cf3e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf3d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf3c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf3b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf3a0u>>(type);
}

void PlayerGrabStand::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 1u)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cf3f4u), 1u,
                          -1.0f);
}

void PlayerGrabStand::calc_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    detail::vcallAt<void>(this, 0xc, 0x104);
}

bool PlayerGrabStand::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c91138, &PlayerGrabStand::enter_);
BOTW_EXPORT(0x02c91190, &PlayerGrabStand::calc_);
BOTW_EXPORT(0x02c91644, &PlayerGrabStand::isChangeable);
BOTW_EXPORT(0x02c914b0, &PlayerGrabStand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c915f0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c910d4, &constructActionWithPad<PlayerGrabStand, 0x101cf414u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
