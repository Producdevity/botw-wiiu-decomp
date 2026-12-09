// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnimalMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873ccu, 0x104873d0u, 0x100179dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104873c4u, 0x104873c8u, 0x100179ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100179bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100179acu>>(type);
}

BOTW_EXPORT(0x020c5aa4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020c5e98u>);
BOTW_EXPORT(0x020c5cf0, &AnimalMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c5a34, &constructActionWithPad<AnimalMove, 0x10017a0cu, 0x020c5decu, 0x28u>);

} // namespace uking::action
