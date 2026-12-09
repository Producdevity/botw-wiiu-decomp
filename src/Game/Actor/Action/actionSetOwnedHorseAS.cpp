// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetOwnedHorseAS.h"

namespace uking::action {

void SetOwnedHorseAS::loadParams_() { getDynamicParam(&mASName_d, "ASName"); }

bool SetOwnedHorseAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a534u, 0x1048a538u, 0x1009bef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009bee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009bed4u>>(type);
}

BOTW_EXPORT(0x023a8104, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a8350, &SetOwnedHorseAS::loadParams_);
BOTW_EXPORT(0x023a8754, &SetOwnedHorseAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
