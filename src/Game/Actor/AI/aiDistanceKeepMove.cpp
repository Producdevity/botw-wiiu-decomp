// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDistanceKeepMove.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool DistanceKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba34u, 0x1048ba30u, 0x100e1040u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ba2cu, 0x1048ba28u, 0x100e1030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e1020u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e1010u>>(type);
}

bool DistanceKeepMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x029662dcu, this, heap);
}

void DistanceKeepMove::leave_() { botw::abi::tail_call<void>(0x02966938u, this); }

void DistanceKeepMove::loadParams_() {
    botw::abi::call<void>(0x0296693cu, this); // uking::ai::WaitNearTarget::loadParams_
    getStaticParam(&mStartBackDistOffset_s, "StartBackDistOffset");
}

BOTW_EXPORT(0x025652d8, &DistanceKeepMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02564c04, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02966288u>);
BOTW_EXPORT(0x02564c58, &DistanceKeepMove::init_);
BOTW_EXPORT(0x0256508c, &DistanceKeepMove::leave_);
BOTW_EXPORT(0x02565090, &DistanceKeepMove::loadParams_);

BOTW_EXPORT(0x02564b98, (&constructAiZero<DistanceKeepMove, 0x029661f0u, 0x100e109cu, 0x4u>));

} // namespace uking::ai
