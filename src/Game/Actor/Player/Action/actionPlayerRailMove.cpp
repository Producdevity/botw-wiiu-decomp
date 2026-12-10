// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerRailMove.h"

namespace uking::action {

bool PlayerRailMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffd8u, 0x10491078u, 0x101d603cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fe44u, 0x10490eb8u, 0x101d602cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d601cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d600cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d5ffcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d5fecu>>(type);
}

void PlayerRailMove::loadParams_() {
    botw::abi::call<void>(0x02c81090u, this);
    getDynamicParam(&mRailName_d, "RailName");
}

BOTW_EXPORT(0x02cc09a8, &PlayerRailMove::loadParams_);
BOTW_EXPORT(0x02cc0ffc, &PlayerRailMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cc117c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
