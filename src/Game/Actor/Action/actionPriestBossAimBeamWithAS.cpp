// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossAimBeamWithAS.h"

namespace uking::action {

bool PriestBossAimBeamWithAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870e8u, 0x104870ecu, 0x10010ba4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104870e4u, 0x104870e0u, 0x10010b94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10010b84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10010b74u>>(type);
}

bool PriestBossAimBeamWithAS::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02088d8cu, this, heap);
}
void PriestBossAimBeamWithAS::leave_() { botw::abi::tail_call<void>(0x02088e68u, this); }

void PriestBossAimBeamWithAS::loadParams_() {
    botw::abi::call<void>(0x02088e78u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02089ca8, &PriestBossAimBeamWithAS::loadParams_);
BOTW_EXPORT(0x02089c10, &PriestBossAimBeamWithAS::init_);
BOTW_EXPORT(0x02089ca4, &PriestBossAimBeamWithAS::leave_);
BOTW_EXPORT(0x02089bbc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02088d2cu>);
BOTW_EXPORT(0x02089e58, &PriestBossAimBeamWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
