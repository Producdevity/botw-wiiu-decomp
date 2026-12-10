// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGuardBreak.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGuardBreak::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff28u, 0x10490fc8u, 0x101cfbe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cfbd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cfbc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cfbb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cfba0u>>(type);
}

void PlayerGuardBreak::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
        detail::vcallAt<void>(this, 0xc, 0x104);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_2 & 0xfffffffdu)));
    botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
    detail::vcallAt<void>(this, 0xc, 0x104);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

bool PlayerGuardBreak::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c93840, &PlayerGuardBreak::calc_);
BOTW_EXPORT(0x02c93d04, &PlayerGuardBreak::isChangeable);
BOTW_EXPORT(0x02c93b70, &PlayerGuardBreak::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c93cb0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c936f8, &constructActionWithPad<PlayerGuardBreak, 0x101cfc14u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
