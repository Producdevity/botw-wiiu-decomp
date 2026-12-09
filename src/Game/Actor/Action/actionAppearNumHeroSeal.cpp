// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearNumHeroSeal.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void AppearNumHeroSeal::loadParams_() { getDynamicParam(&mRelicPattern_d, "RelicPattern"); }

bool AppearNumHeroSeal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d60u, 0x10486d64u, 0x1000aee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000aed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000aec0u>>(type);
}

BOTW_EXPORT(0x0206ac24, &constructAction<AppearNumHeroSeal, 0x1000af14u>);
BOTW_EXPORT(0x0206ac90, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0206acfc, &AppearNumHeroSeal::loadParams_);
BOTW_EXPORT(0x0206b2f0, &AppearNumHeroSeal::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
