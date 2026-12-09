// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDrown.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerDrown::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feecu, 0x10490f90u, 0x101cddc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cddb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cdd78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cdd68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cdd58u>>(type);
}

BOTW_EXPORT(0x02c89340, &PlayerDrown::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c89480, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c88c0c, &constructActionWithPad<PlayerDrown, 0x101cde14u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
