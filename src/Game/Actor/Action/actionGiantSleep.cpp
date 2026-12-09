// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantSleep.h"

namespace uking::action {

void GiantSleep::loadParams_() {
    botw::abi::call<void>(0x023e7dacu, this); // base::loadParams_
    getStaticParam(&mRidableRigidBodyName_s, "RidableRigidBodyName");
    getStaticParam(&mASName_s, "ASName");
}

bool GiantSleep::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489170u, 0x10489174u, 0x1006542cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489168u, 0x1048916cu, 0x1006541cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006540cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100653fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100653ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100653dcu>>(type);
}

bool GiantSleep::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023e7b9cu, this, heap);
}
void GiantSleep::calc_() { botw::abi::tail_call<void>(0x023e7c4cu, this); }

BOTW_EXPORT(0x0225fa54, &GiantSleep::init_);
BOTW_EXPORT(0x0225fb8c, &GiantSleep::calc_);
BOTW_EXPORT(0x0225fcc4, &GiantSleep::loadParams_);

BOTW_EXPORT(0x0225fa00, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023e7b48u>);
BOTW_EXPORT(0x0225ff08, &GiantSleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
