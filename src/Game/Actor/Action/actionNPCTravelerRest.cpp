// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTravelerRest.h"

namespace uking::action {

void NPCTravelerRest::loadParams_() { getDynamicParam(&mIsWarpHorse_d, "IsWarpHorse"); }

bool NPCTravelerRest::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489eacu, 0x10489eb0u, 0x10087748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10087738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10087728u>>(type);
}

BOTW_EXPORT(0x02333cc0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0233463c, &NPCTravelerRest::loadParams_);
BOTW_EXPORT(0x02334a74, &NPCTravelerRest::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
