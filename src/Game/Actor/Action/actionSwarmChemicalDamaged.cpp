// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmChemicalDamaged.h"

namespace uking::action {

void SwarmChemicalDamaged::loadParams_() {
    botw::abi::call<void>(0x024073dcu, this); // base::loadParams_
    getStaticParam(&mResetChemicalTimer_s, "ResetChemicalTimer");
    getStaticParam(&mIsResetAllObject_s, "IsResetAllObject");
}

bool SwarmChemicalDamaged::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa40u, 0x1048aa44u, 0x100ab758u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa38u, 0x1048aa3cu, 0x100ab748u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa24u, 0x1048aa20u, 0x100ab738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ab728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ab718u>>(type);
}

bool SwarmChemicalDamaged::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x024071acu, this, heap);
}

void SwarmChemicalDamaged::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0240648cu, this);
    botw::abi::call<void>(0x024071b0u, this);
}

void SwarmChemicalDamaged::leave_() {
    botw::abi::call<void>(0x024073d8u, this);
    botw::abi::call<void>(0x0240639cu, this);
}

BOTW_EXPORT(0x02406660, &SwarmChemicalDamaged::enter_);
BOTW_EXPORT(0x0240671c, &SwarmChemicalDamaged::leave_);
BOTW_EXPORT(0x02406398, &SwarmChemicalDamaged::init_);
BOTW_EXPORT(0x02406750, &SwarmChemicalDamaged::loadParams_);

BOTW_EXPORT(0x02406344, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02407158u>);
BOTW_EXPORT(0x02406fac, &SwarmChemicalDamaged::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
