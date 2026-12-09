// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBindActionUseParentPickInfo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BindActionUseParentPickInfo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a08u, 0x10487a0cu, 0x10025b60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487a00u, 0x10487a04u, 0x10025b50u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x10025b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10025b30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10025b20u>>(type);
}

BOTW_EXPORT(0x02118200, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021174c8u>);
BOTW_EXPORT(0x021183cc, &BindActionUseParentPickInfo::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0211819c,
            &constructActionWithPad<BindActionUseParentPickInfo, 0x10025b78u, 0x02117438u, 0x94u>);

} // namespace uking::action
