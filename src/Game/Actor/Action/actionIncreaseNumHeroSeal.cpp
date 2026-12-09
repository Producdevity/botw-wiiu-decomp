// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIncreaseNumHeroSeal.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void IncreaseNumHeroSeal::loadParams_() {
    getDynamicParam(&mRelicPattern_d, "RelicPattern");
    getDynamicParam(&mValue_d, "Value");
}

bool IncreaseNumHeroSeal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048701cu, 0x10487020u, 0x1000ee38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000ee28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000ee18u>>(type);
}

BOTW_EXPORT(0x020805c0, &constructAction<IncreaseNumHeroSeal, 0x1000eed4u>);
BOTW_EXPORT(0x02080630, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020807e0, &IncreaseNumHeroSeal::loadParams_);
BOTW_EXPORT(0x02080f28, &IncreaseNumHeroSeal::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
