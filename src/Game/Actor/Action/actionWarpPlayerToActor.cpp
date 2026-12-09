// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPlayerToActor.h"

namespace uking::action {

void WarpPlayerToActor::loadParams_() {
    botw::abi::call<void>(0x0215c9f4u, this); // base::loadParams_
    getDynamicParam(&mDestinationX_d, "DestinationX");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDirectionY_d, "DirectionY");
    getDynamicParam(&mRotToVec3f_d, "RotToVec3f");
    getDynamicParam(&mRelativeDist_d, "RelativeDist");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mOnGround_d, "OnGround");
    getDynamicParam(&mGameDataVec3fRotDir_d, "GameDataVec3fRotDir");
    getDynamicParam(&mIsOffsetBaseTargetActor_d, "IsOffsetBaseTargetActor");
}

bool WarpPlayerToActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aeb0u, 0x1048aeacu, 0x100b9004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e98u, 0x10487e9cu, 0x100b8ff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8fe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8fd4u>>(type);
}

BOTW_EXPORT(0x0244edc0, &WarpPlayerToActor::loadParams_);

BOTW_EXPORT(0x0244ed5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0215c38cu>);
BOTW_EXPORT(0x024507cc, &WarpPlayerToActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
