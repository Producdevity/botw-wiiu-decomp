#include "Game/Actor/AI/aiDieSelectChemicalPlus.h"

namespace uking::ai {

bool DieSelectChemicalPlus::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02563494u, this, heap);
}

void DieSelectChemicalPlus::leave_() { botw::abi::call<void>(0x02563630u, this); }

bool DieSelectChemicalPlus::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b80cu, 0x1048b810u, 0x100e0b5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b804u, 0x1048b808u, 0x100e0b4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e0b3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e0b2cu>>(type);
}

void DieSelectChemicalPlus::loadParams_() { botw::abi::call<void>(0x02563634u, this); }

BOTW_EXPORT(0x02563d8c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02563440u>);
BOTW_EXPORT(0x02563de0, &DieSelectChemicalPlus::init_);
BOTW_EXPORT(0x02563dec, &DieSelectChemicalPlus::leave_);
BOTW_EXPORT(0x025641a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025641dc, &aiPostLeave);
BOTW_EXPORT(0x025641f4, &DieSelectChemicalPlus::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02563d28, (&constructAiZero<DieSelectChemicalPlus, 0x025633dcu, 0x100e0bb0u, 0x0u>));
BOTW_EXPORT(0x02563df0, &DieSelectChemicalPlus::loadParams_);

} // namespace uking::ai
