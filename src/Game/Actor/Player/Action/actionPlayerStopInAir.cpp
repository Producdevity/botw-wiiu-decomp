// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStopInAir.h"

#include "Game/Actor/Action/actionSkeleton.h"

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

BOTW_EXPORT(0x02cde4a0, &PlayerStopInAir::loadParams_);

BOTW_EXPORT(0x02cdeab0, &PlayerStopInAir::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdebf0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cdec44, &PlayerStopInAir::isChangeable);

BOTW_EXPORT(0x02cddc50, &constructActionWithPad<PlayerStopInAir, 0x101d9abcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
