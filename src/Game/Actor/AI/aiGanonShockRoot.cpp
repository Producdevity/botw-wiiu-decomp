// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonShockRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool GanonShockRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c178u, 0x1048c17cu, 0x100fec2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fec1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fec0cu>>(type);
}

bool GanonShockRoot::init_(sead::Heap* heap) { return true; }

void GanonShockRoot::loadParams_() {
    getStaticParam(&mIsDoRecoverAction_s, "IsDoRecoverAction");
    getStaticParam(&mIsGuardJust_s, "IsGuardJust");
}

BOTW_EXPORT(0x02646198, &GanonShockRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02645930, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02645b14, &GanonShockRoot::init_);
BOTW_EXPORT(0x02645e74, &GanonShockRoot::loadParams_);

BOTW_EXPORT(0x026458c0, (&constructAiZero<GanonShockRoot, kAiCtor, 0x100fed00u>));

} // namespace uking::ai
