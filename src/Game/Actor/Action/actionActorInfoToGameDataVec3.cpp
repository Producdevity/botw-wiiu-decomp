// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionActorInfoToGameDataVec3.h"

namespace uking::action {

void ActorInfoToGameDataVec3::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mGameDataVec3fToName_d, "GameDataVec3fToName");
    getDynamicParam(&mParameterName_d, "ParameterName");
}

bool ActorInfoToGameDataVec3::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487274u, 0x10487278u, 0x10014ce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10014cd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10014cc4u>>(type);
}

BOTW_EXPORT(0x020b275c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b3658, &ActorInfoToGameDataVec3::loadParams_);
BOTW_EXPORT(0x020b3e10, &ActorInfoToGameDataVec3::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
