// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStrangeBeacon.h"

namespace uking::action {

bool StrangeBeacon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a9d0u, 0x1048a9d4u, 0x100aab3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aab2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aab1cu>>(type);
}

bool StrangeBeacon::init_(sead::Heap* heap) { return true; }

void StrangeBeacon::loadParams_() {
    getStaticParam(&mSaveFlag_s, "SaveFlag");
    getStaticParam(&mCalcStartFlag_s, "CalcStartFlag");
    getStaticParam(&mKeyName_s, "KeyName");
}

BOTW_EXPORT(0x024034c4, &StrangeBeacon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0240306c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024030c0, &StrangeBeacon::init_);
BOTW_EXPORT(0x02403350, &StrangeBeacon::loadParams_);

} // namespace uking::action
