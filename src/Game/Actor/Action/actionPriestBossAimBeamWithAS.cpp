// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossAimBeamWithAS.h"

#include "Game/Actor/Action/actionCommon.h"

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

void PriestBossAimBeamWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02088d94u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0xf8);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
    detail::writeField<u8>(this, 0x100, static_cast<u8>(0u));
}

BOTW_EXPORT(0x02089c14, &PriestBossAimBeamWithAS::enter_);
BOTW_EXPORT(0x02089ca8, &PriestBossAimBeamWithAS::loadParams_);
BOTW_EXPORT(0x02089c10, &PriestBossAimBeamWithAS::init_);
BOTW_EXPORT(0x02089ca4, &PriestBossAimBeamWithAS::leave_);
BOTW_EXPORT(0x02089bbc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02088d2cu>);
BOTW_EXPORT(0x02089e58, &PriestBossAimBeamWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
