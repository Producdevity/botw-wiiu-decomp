// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLevelFlyLookDownToTgtHeight.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LevelFlyLookDownToTgtHeight::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489954u, 0x10489958u, 0x10078e64u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048994cu, 0x10489950u, 0x10078e54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10078e44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10078e34u>>(type);
}

BOTW_EXPORT(0x022e0ccc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e48b4u>);
BOTW_EXPORT(0x022e0e6c, &LevelFlyLookDownToTgtHeight::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022e0c68,
            &constructActionWithPad<LevelFlyLookDownToTgtHeight, 0x10078e7cu, 0x022e4748u, 0x68u>);

} // namespace uking::action
