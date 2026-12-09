// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIncreaseNumDungeonClearSeal.h"

namespace uking::action {

void IncreaseNumDungeonClearSeal::loadParams_() {
    getStaticParam(&mActorName_s, "ActorName");
    getDynamicParam(&mValue_d, "Value");
}

bool IncreaseNumDungeonClearSeal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489670u, 0x10489674u, 0x10071d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10071d40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10071d30u>>(type);
}

BOTW_EXPORT(0x022a8774, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a88bc, &IncreaseNumDungeonClearSeal::loadParams_);
BOTW_EXPORT(0x022a8ec8, &IncreaseNumDungeonClearSeal::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
