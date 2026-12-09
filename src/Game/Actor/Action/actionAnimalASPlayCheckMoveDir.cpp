// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalASPlayCheckMoveDir.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnimalASPlayCheckMoveDir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873b8u, 0x104873b4u, 0x10016e84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x10016e74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016e64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10016e54u>>(type);
}

BOTW_EXPORT(0x020c1434, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e7c20u>);
BOTW_EXPORT(0x020c1acc, &AnimalASPlayCheckMoveDir::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c13d0,
            &constructActionWithPad<AnimalASPlayCheckMoveDir, 0x10016eb8u, 0x021e7b34u, 0x24u>);

} // namespace uking::action
