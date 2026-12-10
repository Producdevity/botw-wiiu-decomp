// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerParashawlGlide.h"

namespace uking::action {

bool PlayerParashawlGlide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffc4u, 0x10491064u, 0x101d4e4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ff70u, 0x10491010u, 0x101d4e3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d4e2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d4e0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d4dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4decu>>(type);
}

void PlayerParashawlGlide::loadParams_() {
    botw::abi::call<void>(0x02cb8a48u, this);
    getStaticParam(&mEnergyGlide_s, "EnergyGlide");
    getStaticParam(&mNoEnergyTime_s, "NoEnergyTime");
}

BOTW_EXPORT(0x02cb74dc, &PlayerParashawlGlide::loadParams_);
BOTW_EXPORT(0x02cb7810, &PlayerParashawlGlide::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb7990, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
