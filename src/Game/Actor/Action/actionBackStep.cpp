// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackStep.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BackStep::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048781cu, 0x10487820u, 0x1001fefcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487814u, 0x10487818u, 0x1001feecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048780cu, 0x10487810u, 0x1001fedcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1001feccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001febcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001feacu>>(type);
}

BOTW_EXPORT(0x020faa88, &BackStep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020fac08, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020fca24u>);

BOTW_EXPORT(0x020fa8bc, &constructActionWithPad<BackStep, 0x1001ff50u, 0x020fc9b8u, 0x78u>);

} // namespace uking::action
