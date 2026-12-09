// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsFireDroneRailMove.h"

namespace uking::action {

void RemainsFireDroneRailMove::loadParams_() {
    getStaticParam(&mNearDistance_s, "NearDistance");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mTargetSpeed_a, "TargetSpeed");
}

bool RemainsFireDroneRailMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a24cu, 0x1048a248u, 0x10092f54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10092f44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10092f34u>>(type);
}

BOTW_EXPORT(0x023778a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023785e4, &RemainsFireDroneRailMove::loadParams_);
BOTW_EXPORT(0x02378afc, &RemainsFireDroneRailMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
