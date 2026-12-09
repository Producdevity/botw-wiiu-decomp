// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSimpleLineBeam.h"

namespace uking::action {

void SimpleLineBeam::loadParams_() {
    getStaticParam(&mIsGuarantee_s, "IsGuarantee");
    getStaticParam(&mType_s, "Type");
    getStaticParam(&mIsGuardPierces_s, "IsGuardPierces");
    getStaticParam(&mIsSetAtIgnoreObstacle_s, "IsSetAtIgnoreObstacle");
}

bool SimpleLineBeam::init_(sead::Heap* heap) { return true; }

bool SimpleLineBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f70u, 0x10488f6cu, 0x1009fa1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009fa0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009f9fcu>>(type);
}

BOTW_EXPORT(0x023ba6f0, &SimpleLineBeam::loadParams_);

BOTW_EXPORT(0x023ba32c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023ba380, &SimpleLineBeam::init_);
BOTW_EXPORT(0x023ba9c8, &SimpleLineBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
