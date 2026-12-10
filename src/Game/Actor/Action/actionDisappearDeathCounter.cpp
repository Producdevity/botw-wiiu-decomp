// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDisappearDeathCounter.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DisappearDeathCounter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f08u, 0x10487f0cu, 0x1003264cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003263cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003262cu>>(type);
}

void DisappearDeathCounter::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gval_1 = detail::readGlobalPtr(0x1046d3acu);
    if (gval_1 != nullptr) {
        detail::setFinished(this);
        mFlags.set(Flag_Changeable);
        return;
    } else {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }
}

void DisappearDeathCounter::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    detail::vcallAt<void>(this, 0xc, 0x24);
}

BOTW_EXPORT(0x02162220, &DisappearDeathCounter::enter_);
BOTW_EXPORT(0x0216227c, &DisappearDeathCounter::calc_);
BOTW_EXPORT(0x02162160, &constructAction<DisappearDeathCounter, 0x10032850u>);
BOTW_EXPORT(0x021621c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02162a90, &DisappearDeathCounter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
