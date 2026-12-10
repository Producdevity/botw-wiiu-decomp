// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaLocation.h"

namespace uking::action {

bool AreaLocation::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048765cu, 0x10487660u, 0x1001c308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001c260u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001c250u>>(type);
}

void AreaLocation::loadParams_() {
    getMapUnitParam(&mLocationPriority_m, "LocationPriority");
    getMapUnitParam(&mMessageID_m, "MessageID");
}

void AreaLocation::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x020df5b8u, this, params);
}
void AreaLocation::calc_() { botw::abi::tail_call<void>(0x020df5b8u, this); }

BOTW_EXPORT(0x020df66c, &AreaLocation::enter_);
BOTW_EXPORT(0x020df670, &AreaLocation::calc_);
BOTW_EXPORT(0x020dfc44, &AreaLocation::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020df730, &AreaLocation::loadParams_);

} // namespace uking::action
