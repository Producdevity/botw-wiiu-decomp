// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChemicalGiantArmorRoot.h"

namespace uking::ai {

bool ChemicalGiantArmorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7b0u, 0x1048b7b4u, 0x100d9918u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b7a8u, 0x1048b7acu, 0x100d9908u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d98f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d98e8u>>(type);
}

bool ChemicalGiantArmorRoot::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02652224u, this, heap);
}

void ChemicalGiantArmorRoot::loadParams_() {
    botw::abi::call<void>(0x02652838u, this); // base::loadParams_
    getStaticParam(&mElectricTime_s, "ElectricTime");
    getStaticParam(&mElectricDamageScale_s, "ElectricDamageScale");
}

BOTW_EXPORT(0x0253d7ac, &ChemicalGiantArmorRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0253d2a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026521d0u>);
BOTW_EXPORT(0x0253d2fc, &ChemicalGiantArmorRoot::init_);
BOTW_EXPORT(0x0253d648, &ChemicalGiantArmorRoot::loadParams_);

} // namespace uking::ai
