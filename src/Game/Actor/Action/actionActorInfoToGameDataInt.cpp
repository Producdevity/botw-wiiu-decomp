// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionActorInfoToGameDataInt.h"

namespace uking::action {

void ActorInfoToGameDataInt::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mGameDataIntToName_d, "GameDataIntToName");
    getDynamicParam(&mParameterName_d, "ParameterName");
}

bool ActorInfoToGameDataInt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048726cu, 0x10487270u, 0x10014b64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10014b54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10014b44u>>(type);
}

BOTW_EXPORT(0x020b1ae0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b1f00, &ActorInfoToGameDataInt::loadParams_);
BOTW_EXPORT(0x020b2584, &ActorInfoToGameDataInt::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
