// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLimitedTimeredActorCreator.h"

namespace uking::ai {

bool LimitedTimeredActorCreator::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca40u, 0x1048ca44u, 0x1011f634u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011f624u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011f614u>>(type);
}

void LimitedTimeredActorCreator::leave_() { botw::abi::tail_call<void>(0x0272e8e0u, this); }

void LimitedTimeredActorCreator::loadParams_() {
    getStaticParam(&mCreateTimer_s, "CreateTimer");
    getStaticParam(&mCreateTimerRand_s, "CreateTimerRand");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getMapUnitParam(&mCreateLimit_m, "CreateLimit");
    getMapUnitParam(&mActorName_m, "ActorName");
    getAITreeVariable(&mGeneratedActorLink_a, "GeneratedActorLink");
}

BOTW_EXPORT(0x0272f61c, &LimitedTimeredActorCreator::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272f1b8, &LimitedTimeredActorCreator::leave_);
BOTW_EXPORT(0x0272f1bc, &LimitedTimeredActorCreator::loadParams_);

} // namespace uking::ai
