// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianStopWait.h"

namespace uking::action {

bool GuardianStopWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489368u, 0x10489364u, 0x1006a068u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048926cu, 0x10489270u, 0x1006a058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006a048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006a038u>>(type);
}

bool GuardianStopWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0226c884u, this, heap);
}

void GuardianStopWait::loadParams_() {
    botw::abi::call<void>(0x0226ca64u, this);
    getStaticParam(&mSpeed_s, "Speed");
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
    getDynamicParam(&mDynStopPos_d, "DynStopPos");
}

BOTW_EXPORT(0x02278728, &GuardianStopWait::loadParams_);
BOTW_EXPORT(0x02278628, &GuardianStopWait::init_);
BOTW_EXPORT(0x02279030, &GuardianStopWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
