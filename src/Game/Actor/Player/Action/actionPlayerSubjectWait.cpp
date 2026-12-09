// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSubjectWait.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSubjectWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490054u, 0x104910f0u, 0x101d9c04u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d9bf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d9be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d9bd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d9bc4u>>(type);
}

BOTW_EXPORT(0x02cdf500, &PlayerSubjectWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdf640, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cdec4c, &constructActionWithPad<PlayerSubjectWait, 0x101d9c60u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
