// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutReverse.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerCutReverse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fea4u, 0x10490f20u, 0x101cb0a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cb098u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cb088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cb078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cb068u>>(type);
}

void PlayerCutReverse::calc_() {
    botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
    detail::vcallAt<void>(this, 0xc, 0x104);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

bool PlayerCutReverse::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c73c74, &PlayerCutReverse::calc_);
BOTW_EXPORT(0x02c7411c, &PlayerCutReverse::isChangeable);
BOTW_EXPORT(0x02c73f88, &PlayerCutReverse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c740c8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c73b64, &constructActionWithPad<PlayerCutReverse, 0x101cb0dcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
