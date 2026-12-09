// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDisappearNumHeroSeal.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DisappearNumHeroSeal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486edcu, 0x10486ee0u, 0x1000d0b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000d0a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000d098u>>(type);
}

bool DisappearNumHeroSeal::oneShot_() { return botw::abi::tail_call<bool>(0x03075454u, this); }

BOTW_EXPORT(0x02076b78, &DisappearNumHeroSeal::oneShot_);
BOTW_EXPORT(0x02076ac0, &constructAction<DisappearNumHeroSeal, 0x1000d0dcu>);
BOTW_EXPORT(0x02076b24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02076e40, &DisappearNumHeroSeal::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
