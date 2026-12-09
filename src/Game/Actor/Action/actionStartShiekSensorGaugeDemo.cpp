// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStartShiekSensorGaugeDemo.h"

namespace uking::action {

bool StartShiekSensorGaugeDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a960u, 0x1048a964u, 0x100a925cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a924cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a923cu>>(type);
}

bool StartShiekSensorGaugeDemo::init_(sead::Heap* heap) { return true; }

void StartShiekSensorGaugeDemo::leave_() {}

void StartShiekSensorGaugeDemo::loadParams_() { getDynamicParam(&mReactionNum_d, "ReactionNum"); }

BOTW_EXPORT(0x023f9724, &StartShiekSensorGaugeDemo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f905c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f90b0, &StartShiekSensorGaugeDemo::init_);
BOTW_EXPORT(0x023f9130, &StartShiekSensorGaugeDemo::leave_);
BOTW_EXPORT(0x023f9134, &StartShiekSensorGaugeDemo::loadParams_);

} // namespace uking::action
