// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalFollow.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnimalFollow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487480u, 0x10487484u, 0x10017508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487478u, 0x1048747cu, 0x100174f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100174e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100174d8u>>(type);
}

BOTW_EXPORT(0x020c3d10, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02281e58u>);
BOTW_EXPORT(0x020c3f78, &AnimalFollow::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c3ca4, &constructActionWithPad<AnimalFollow, 0x10017530u, 0x02281d44u, 0x58u>);

} // namespace uking::action
