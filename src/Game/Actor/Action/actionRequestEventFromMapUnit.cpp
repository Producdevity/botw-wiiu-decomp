// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRequestEventFromMapUnit.h"

namespace uking::action {

bool RequestEventFromMapUnit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2e8u, 0x1048a2ecu, 0x10095018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10094ff8u>>(type);
}

bool RequestEventFromMapUnit::init_(sead::Heap* heap) { return true; }

void RequestEventFromMapUnit::leave_() {}

void RequestEventFromMapUnit::loadParams_() {
    getStaticParam(&mIsWaitStartEvent_s, "IsWaitStartEvent");
    getStaticParam(&mASKey_s, "ASKey");
    getMapUnitParam(&mEventFlowName_m, "EventFlowName");
    getMapUnitParam(&mEventFlowEntryName_m, "EventFlowEntryName");
}

BOTW_EXPORT(0x023860b8, &RequestEventFromMapUnit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023856b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0238570c, &RequestEventFromMapUnit::init_);
BOTW_EXPORT(0x02385848, &RequestEventFromMapUnit::leave_);
BOTW_EXPORT(0x0238584c, &RequestEventFromMapUnit::loadParams_);

} // namespace uking::action
