// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirWallHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AirWallHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487334u, 0x10487338u, 0x10016418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016408u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100163f8u>>(type);
}

BOTW_EXPORT(0x020be4b8, &constructAction<AirWallHorse, 0x10016458u>);
BOTW_EXPORT(0x020be51c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020be7c8, &AirWallHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
