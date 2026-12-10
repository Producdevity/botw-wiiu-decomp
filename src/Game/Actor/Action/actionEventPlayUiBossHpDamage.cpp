// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiBossHpDamage.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventPlayUiBossHpDamage::loadParams_() { getDynamicParam(&mClipIndex_d, "ClipIndex"); }

bool EventPlayUiBossHpDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488430u, 0x10488434u, 0x1004019cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004018cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004017cu>>(type);
}

void EventPlayUiBossHpDamage::calc_() { botw::abi::tail_call<void>(0x030ea2ccu, this); }

BOTW_EXPORT(0x021b1a44, &EventPlayUiBossHpDamage::calc_);
BOTW_EXPORT(0x021b18c0, &constructAction<EventPlayUiBossHpDamage, 0x100401ccu>);
BOTW_EXPORT(0x021b192c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b1a4c, &EventPlayUiBossHpDamage::loadParams_);
BOTW_EXPORT(0x021b1e68, &EventPlayUiBossHpDamage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
