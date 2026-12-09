// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayASForAnimalUnit.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayASForAnimalUnit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487364u, 0x10487368u, 0x1008d7e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x1008d7d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008d7c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008d7b8u>>(type);
}

BOTW_EXPORT(0x02357290, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e7c20u>);
BOTW_EXPORT(0x0235747c, &PlayASForAnimalUnit::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0235722c,
            &constructActionWithPad<PlayASForAnimalUnit, 0x1008d800u, 0x021e7b34u, 0x24u>);

} // namespace uking::action
