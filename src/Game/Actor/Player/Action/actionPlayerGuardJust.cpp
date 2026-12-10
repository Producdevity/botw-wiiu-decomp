// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGuardJust.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGuardJust::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff2cu, 0x10490fccu, 0x101cfd6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cfd5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cfd4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cfd3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cfd2cu>>(type);
}

void PlayerGuardJust::loadParams_() { getStaticParam(&mForceSlowTime_s, "ForceSlowTime"); }

void PlayerGuardJust::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 0x10000000u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_2 | 0x4000000u)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cfd80u), 1u,
                          -1.0f);
}

bool PlayerGuardJust::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c93d80, &PlayerGuardJust::enter_);
BOTW_EXPORT(0x02c945d0, &PlayerGuardJust::isChangeable);
BOTW_EXPORT(0x02c94138, &PlayerGuardJust::loadParams_);
BOTW_EXPORT(0x02c9443c, &PlayerGuardJust::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9457c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c93d14, &constructActionWithPad<PlayerGuardJust, 0x101cfdb0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
