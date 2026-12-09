// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKillSelectActor.h"

namespace uking::action {

void KillSelectActor::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

bool KillSelectActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048702cu, 0x10487030u, 0x1000eff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000efe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000efd4u>>(type);
}

BOTW_EXPORT(0x020810a8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02081464, &KillSelectActor::loadParams_);
BOTW_EXPORT(0x02082070, &KillSelectActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
