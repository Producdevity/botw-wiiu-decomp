// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMsg2CameraResetInterpolate.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Msg2CameraResetInterpolate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b68u, 0x10489b6cu, 0x1007e708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007e6f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007e6e8u>>(type);
}

void Msg2CameraResetInterpolate::loadParams_() {
    getDynamicParam(&mInterpolateParam_d, "InterpolateParam");
}

BOTW_EXPORT(0x02301c90, &Msg2CameraResetInterpolate::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02301d4c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02301868, &Msg2CameraResetInterpolate::loadParams_);

BOTW_EXPORT(0x02301740, &constructAction<Msg2CameraResetInterpolate, 0x1007e734u>);

} // namespace uking::action
