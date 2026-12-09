// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeFreeMovingForDemo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ChangeFreeMovingForDemo::loadParams_() { getDynamicParam(&mSetFreeMoving_d, "SetFreeMoving"); }

bool ChangeFreeMovingForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e0cu, 0x10486e10u, 0x1000b9b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000b9a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000b990u>>(type);
}

BOTW_EXPORT(0x0206f690, &constructAction<ChangeFreeMovingForDemo, 0x1000b9e0u>);
BOTW_EXPORT(0x0206f6fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0206f884, &ChangeFreeMovingForDemo::loadParams_);
BOTW_EXPORT(0x0206fca0, &ChangeFreeMovingForDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
