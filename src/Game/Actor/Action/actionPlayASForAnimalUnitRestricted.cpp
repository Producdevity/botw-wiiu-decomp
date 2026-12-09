// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayASForAnimalUnitRestricted.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayASForAnimalUnitRestricted::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a074u, 0x1048a078u, 0x1008d950u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487364u, 0x10487368u, 0x1008d940u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x1008d930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008d920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008d910u>>(type);
}

BOTW_EXPORT(0x023575dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357290u>);
BOTW_EXPORT(0x023577b4, &PlayASForAnimalUnitRestricted::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x02357578,
    &constructActionWithPad<PlayASForAnimalUnitRestricted, 0x1008d968u, 0x0235722cu, 0x24u>);

} // namespace uking::action
