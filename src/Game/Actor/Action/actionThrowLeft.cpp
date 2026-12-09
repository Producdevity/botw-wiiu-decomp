// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionThrowLeft.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ThrowLeft::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ac4cu, 0x1048ac50u, 0x100b15e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ac44u, 0x1048ac48u, 0x100b15d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b15c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b15b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b15a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b1594u>>(type);
}

BOTW_EXPORT(0x02425100, &ThrowLeft::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02425280, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02424fdc, &constructActionWithPad<ThrowLeft, 0x100b1604u, 0x02424aacu, 0x24u>);

} // namespace uking::action
