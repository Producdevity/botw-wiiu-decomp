// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseMoveToSafePos.h"

namespace uking::action {

bool HorseMoveToSafePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489448u, 0x1048944cu, 0x1006c82cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x1006c79cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006c78cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006c77cu>>(type);
}

bool HorseMoveToSafePos::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032ca8b0u, this, heap);
}

void HorseMoveToSafePos::loadParams_() {
    botw::abi::call<void>(0x032cbc04u, this); // uking::action::AnimalMoveGuidedBase::loadParams_
    getStaticParam(&mSearchRadius_s, "SearchRadius");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getStaticParam(&mResolvePenetrationRadiusScale_s, "ResolvePenetrationRadiusScale");
    getStaticParam(&mResolvePenetrationSearchRadius_s, "ResolvePenetrationSearchRadius");
    getStaticParam(&mSetEndIfCurrentFaceIsSafe_s, "SetEndIfCurrentFaceIsSafe");
}

BOTW_EXPORT(0x022854c4, &HorseMoveToSafePos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02284858, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022848ac, &HorseMoveToSafePos::init_);
BOTW_EXPORT(0x02285230, &HorseMoveToSafePos::loadParams_);

} // namespace uking::action
