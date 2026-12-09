// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionViewLevelFlyMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ViewLevelFlyMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048adf8u, 0x1048adf4u, 0x100b6d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048adf0u, 0x1048adecu, 0x100b6d40u>,
        sead::RuntimeTypeInfo::TypeNode<0x104896a0u, 0x104896a4u, 0x100b6d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x100b6d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b6d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b6d00u>>(type);
}

BOTW_EXPORT(0x02445af4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0246c6bcu>);
BOTW_EXPORT(0x0244637c, &ViewLevelFlyMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02445a88, &constructActionWithPad<ViewLevelFlyMove, 0x100b6d80u, 0x0246c5f4u, 0xecu>);

} // namespace uking::action
