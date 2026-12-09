// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemClimbedSelect.h"

namespace uking::ai {

bool GolemClimbedSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c248u, 0x1048c24cu, 0x10101dd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10101dc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10101db8u>>(type);
}

bool GolemClimbedSelect::init_(sead::Heap* heap) { return true; }

void GolemClimbedSelect::leave_() {}

void GolemClimbedSelect::loadParams_() {
    getStaticParam(&mClimbTime_s, "ClimbTime");
    getAITreeVariable(&mGolemClimbedTime_a, "GolemClimbedTime");
}

BOTW_EXPORT(0x0265a060, &GolemClimbedSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02659cfc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02659d50, &GolemClimbedSelect::init_);
BOTW_EXPORT(0x02659f2c, &GolemClimbedSelect::leave_);
BOTW_EXPORT(0x02659f30, &GolemClimbedSelect::loadParams_);

} // namespace uking::ai
