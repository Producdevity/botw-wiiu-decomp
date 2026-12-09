// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainElectricCannonRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RemainElectricCannonRoot::loadParams_() {
    botw::abi::call<void>(0x0271529cu, this); // uking::ai::LargeCannonRoot::loadParams_
    getStaticParam(&mSearchMaxDistLoiter_s, "SearchMaxDistLoiter");
}

bool RemainElectricCannonRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02714f3cu, this, heap);
}

void RemainElectricCannonRoot::leave_() { botw::abi::call<void>(0x02715298u, this); }

bool RemainElectricCannonRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d708u, 0x1048d70cu, 0x101479acu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c888u, 0x1048c884u, 0x1014799cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014798cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014797cu>>(type);
}

BOTW_EXPORT(0x0285ac78, &RemainElectricCannonRoot::loadParams_);

BOTW_EXPORT(0x0285ac14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0285ac68, &RemainElectricCannonRoot::init_);
BOTW_EXPORT(0x0285ac74, &RemainElectricCannonRoot::leave_);
BOTW_EXPORT(0x0285b0c8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0285b164, &RemainElectricCannonRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
