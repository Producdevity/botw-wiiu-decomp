// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIdleAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void IdleAction::loadParams_() { getDynamicParam(&mDisablePhysics_d, "DisablePhysics"); }

bool IdleAction::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe04u, 0x104925ecu, 0x10281e40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10281e30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10281e20u>>(type);
}

void IdleAction::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    detail::setFinished(this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x03115444, &IdleAction::calc_);
BOTW_EXPORT(0x031151ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03115708, &IdleAction::loadParams_);
BOTW_EXPORT(0x031161fc, &IdleAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
