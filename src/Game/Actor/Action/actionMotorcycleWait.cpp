// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool MotorcycleWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048708cu, 0x10487090u, 0x1000fcf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000fce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000fcd8u>>(type);
}

void MotorcycleWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02086414, &MotorcycleWait::enter_);
BOTW_EXPORT(0x02086354, &constructAction<MotorcycleWait, 0x1000fd48u>);
BOTW_EXPORT(0x020863b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0208669c, &MotorcycleWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
