// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCHorseRide.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void NPCHorseRide::loadParams_() {
    getStaticParam(&mGearLevel_s, "GearLevel");
    getStaticParam(&mGearResetPathNum_s, "GearResetPathNum");
    getStaticParam(&mPlayerNearDistance_s, "PlayerNearDistance");
    getAITreeVariable(&mEventBindUnit_a, "EventBindUnit");
}

bool NPCHorseRide::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce5cu, 0x1048ce58u, 0x1012efccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bd18u, 0x1048bd1cu, 0x1012ef5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012ef4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012ef3cu>>(type);
}

bool NPCHorseRide::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027a3a7c, &NPCHorseRide::loadParams_);

BOTW_EXPORT(0x027a455c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027a461c, &NPCHorseRide::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027a4718, &NPCHorseRide::hasPreDeleteCb);

} // namespace uking::ai
