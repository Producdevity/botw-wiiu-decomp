// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeeAttack.h"

namespace uking::action {

bool BeeAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104879b4u, 0x104879b0u, 0x10024e18u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879acu, 0x104879a8u, 0x10024e08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10024df8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10024de8u>>(type);
}

bool BeeAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021da624u, this, heap);
}
void BeeAttack::calc_() { botw::abi::tail_call<void>(0x021db02cu, this); }
void BeeAttack::leave_() { botw::abi::tail_call<void>(0x021db090u, this); }

void BeeAttack::loadParams_() {
    botw::abi::call<void>(0x021db0e8u, this);
    getStaticParam(&mThroughDist_s, "ThroughDist");
}

BOTW_EXPORT(0x02113df0, &BeeAttack::loadParams_);
BOTW_EXPORT(0x02113ce0, &BeeAttack::init_);
BOTW_EXPORT(0x02113de8, &BeeAttack::calc_);
BOTW_EXPORT(0x02113dec, &BeeAttack::leave_);
BOTW_EXPORT(0x02114128, &BeeAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
