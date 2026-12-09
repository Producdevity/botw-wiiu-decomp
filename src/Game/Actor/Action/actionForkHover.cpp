// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkHover.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkHover::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b90u, 0x10488b94u, 0x10054914u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487928u, 0x10487924u, 0x10054904u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x100548f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100548e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100548d4u>>(type);
}

BOTW_EXPORT(0x0220e1c4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022316e4u>);
BOTW_EXPORT(0x0220e30c, &ForkHover::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0220e160, &constructActionWithPad<ForkHover, 0x1005492cu, 0x022a0150u, 0x18u>);

} // namespace uking::action
