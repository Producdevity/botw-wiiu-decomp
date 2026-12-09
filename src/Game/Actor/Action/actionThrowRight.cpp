// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionThrowRight.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ThrowRight::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ac6cu, 0x1048ac70u, 0x100b1e64u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ac44u, 0x1048ac48u, 0x100b1e54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b1e44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b1e34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b1e24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b1e14u>>(type);
}

BOTW_EXPORT(0x02428318, &ThrowRight::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02428498, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x024281f4, &constructActionWithPad<ThrowRight, 0x100b1e84u, 0x02424aacu, 0x24u>);

} // namespace uking::action
