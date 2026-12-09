// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionActorInfoToGameDataFloat.h"

namespace uking::action {

void ActorInfoToGameDataFloat::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mGameDataFloatToName_d, "GameDataFloatToName");
    getDynamicParam(&mParameterName_d, "ParameterName");
}

bool ActorInfoToGameDataFloat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487264u, 0x10487268u, 0x100149d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100149c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100149b8u>>(type);
}

BOTW_EXPORT(0x020b0e54, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b12a4, &ActorInfoToGameDataFloat::loadParams_);
BOTW_EXPORT(0x020b1928, &ActorInfoToGameDataFloat::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
