// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateObjectsOfOwnedHorse.h"

namespace uking::action {

void CreateObjectsOfOwnedHorse::loadParams_() {
    getDynamicParam(&mHorseReinsActorName_d, "HorseReinsActorName");
    getDynamicParam(&mHorseSaddleActorName_d, "HorseSaddleActorName");
    getDynamicParam(&mHorseManeActorName_d, "HorseManeActorName");
}

bool CreateObjectsOfOwnedHorse::init_(sead::Heap* heap) { return true; }

bool CreateObjectsOfOwnedHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d68u, 0x10487d6cu, 0x1002e1f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002e1e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002e1d8u>>(type);
}

BOTW_EXPORT(0x0214dbcc, &CreateObjectsOfOwnedHorse::loadParams_);

BOTW_EXPORT(0x0214d840, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214d894, &CreateObjectsOfOwnedHorse::init_);
BOTW_EXPORT(0x0214e238, &CreateObjectsOfOwnedHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
