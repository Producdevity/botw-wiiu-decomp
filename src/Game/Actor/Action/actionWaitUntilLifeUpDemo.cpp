// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitUntilLifeUpDemo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaitUntilLifeUpDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae5cu, 0x1048ae60u, 0x100b8288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8268u>>(type);
}

BOTW_EXPORT(0x0244aff8, &constructAction<WaitUntilLifeUpDemo, 0x100b82acu>);
BOTW_EXPORT(0x0244b05c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244b400, &WaitUntilLifeUpDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
