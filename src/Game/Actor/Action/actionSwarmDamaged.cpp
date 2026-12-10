// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmDamaged.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SwarmDamaged::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa38u, 0x1048aa3cu, 0x100ab90cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa24u, 0x1048aa20u, 0x100ab8fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ab8ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ab8dcu>>(type);
}

bool SwarmDamaged::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02407aa8u, this, heap);
}
void SwarmDamaged::calc_() { botw::abi::tail_call<void>(0x0240827cu, this); }
void SwarmDamaged::leave_() { botw::abi::tail_call<void>(0x02408408u, this); }

void SwarmDamaged::loadParams_() {
    botw::abi::call<void>(0x0240840cu, this);
    getStaticParam(&mDeadSubActorMax_s, "DeadSubActorMax");
}

BOTW_EXPORT(0x024073dc, &SwarmDamaged::loadParams_);
BOTW_EXPORT(0x024071ac, &SwarmDamaged::init_);
BOTW_EXPORT(0x024073d4, &SwarmDamaged::calc_);
BOTW_EXPORT(0x024073d8, &SwarmDamaged::leave_);
BOTW_EXPORT(0x02407158, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02407a34u>);
BOTW_EXPORT(0x02407850, &SwarmDamaged::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024070ec, &constructActionWithPad<SwarmDamaged, 0x100ab958u, 0x0240794cu, 0xd0u>);

} // namespace uking::action
