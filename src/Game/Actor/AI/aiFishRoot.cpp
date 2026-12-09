// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFishRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void FishRoot::loadParams_() {
    botw::abi::call<void>(0x02534b3cu, this); // uking::ai::CapturedActorRoot::loadParams_
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOnGroundDepth_s, "OnGroundDepth");
    getStaticParam(&mNextJumpTimeBase_s, "NextJumpTimeBase");
    getStaticParam(&mNextJumpTimeRand_s, "NextJumpTimeRand");
    getStaticParam(&mAllowReturnThreatDist_s, "AllowReturnThreatDist");
    getStaticParam(&mFrameUntilOutOfWater_s, "FrameUntilOutOfWater");
    getStaticParam(&mDistRunFromPlayerOnReturn_s, "DistRunFromPlayerOnReturn");
    getStaticParam(&mIgnoreFoodBase_s, "IgnoreFoodBase");
    getStaticParam(&mIgnoreFoodRand_s, "IgnoreFoodRand");
    getStaticParam(&mIgnoreFoodAfterSuccessBase_s, "IgnoreFoodAfterSuccessBase");
    getStaticParam(&mIgnoreFoodAfterSuccessRand_s, "IgnoreFoodAfterSuccessRand");
}

bool FishRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf80u, 0x1048bf7cu, 0x100f67c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5c8u, 0x1048b5ccu, 0x100f67a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f6728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f6718u>>(type);
}

BOTW_EXPORT(0x02610b38, &FishRoot::loadParams_);

BOTW_EXPORT(0x02613040, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02613088, &FishRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
