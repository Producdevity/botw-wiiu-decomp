// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGravityScaleChange.h"

namespace uking::action {

void ForkGravityScaleChange::loadParams_() { getStaticParam(&mScale_s, "Scale"); }

bool ForkGravityScaleChange::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b78u, 0x10488b7cu, 0x10054504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100544f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100544e4u>>(type);
}

BOTW_EXPORT(0x0220d5c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0220d72c, &ForkGravityScaleChange::loadParams_);
BOTW_EXPORT(0x0220d84c, &ForkGravityScaleChange::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
