// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerKokkoGlide.h"

namespace uking::action {

bool PlayerKokkoGlide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff74u, 0x10491014u, 0x101d2038u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ff70u, 0x10491010u, 0x101d2028u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d1ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d1fe8u>>(type);
}

void PlayerKokkoGlide::loadParams_() {
    botw::abi::call<void>(0x02cb8a48u, this);
    getStaticParam(&mEnergyGlide_s, "EnergyGlide");
    getStaticParam(&mNoEnergyTime_s, "NoEnergyTime");
}

BOTW_EXPORT(0x02ca2cc8, &PlayerKokkoGlide::loadParams_);
BOTW_EXPORT(0x02ca2ffc, &PlayerKokkoGlide::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca317c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
