// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLevelFlyRiseLookingTarget.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LevelFlyRiseLookingTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048995cu, 0x10489960u, 0x10079730u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048994cu, 0x10489950u, 0x10079720u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10079710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10079700u>>(type);
}

BOTW_EXPORT(0x022e44cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e48b4u>);
BOTW_EXPORT(0x022e4638, &LevelFlyRiseLookingTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022e4468,
            &constructActionWithPad<LevelFlyRiseLookingTarget, 0x10079744u, 0x022e4748u, 0x68u>);

} // namespace uking::action
