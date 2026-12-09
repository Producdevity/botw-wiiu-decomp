// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReviveEnemies.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ReviveEnemies::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a350u, 0x1048a354u, 0x10096280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10096270u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10096260u>>(type);
}

BOTW_EXPORT(0x0238a534, &constructAction<ReviveEnemies, 0x10096310u>);
BOTW_EXPORT(0x0238a598, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0238ad90, &ReviveEnemies::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
