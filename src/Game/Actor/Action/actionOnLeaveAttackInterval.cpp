// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnLeaveAttackInterval.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OnLeaveAttackInterval::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fa4u, 0x10489fa8u, 0x1008b080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b060u>>(type);
}

void OnLeaveAttackInterval::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02345e10, &OnLeaveAttackInterval::enter_);
BOTW_EXPORT(0x02345d50, &constructAction<OnLeaveAttackInterval, 0x1008b0b4u>);
BOTW_EXPORT(0x02345db4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02346168, &OnLeaveAttackInterval::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
