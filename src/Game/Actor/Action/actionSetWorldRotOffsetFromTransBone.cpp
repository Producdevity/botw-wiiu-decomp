// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetWorldRotOffsetFromTransBone.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetWorldRotOffsetFromTransBone::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a594u, 0x1048a598u, 0x1009cec4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009ceb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009cea4u>>(type);
}

void SetWorldRotOffsetFromTransBone::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x023abf80, &SetWorldRotOffsetFromTransBone::enter_);
BOTW_EXPORT(0x023abec0, &constructAction<SetWorldRotOffsetFromTransBone, 0x1009cee8u>);
BOTW_EXPORT(0x023abf24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023ac1d8, &SetWorldRotOffsetFromTransBone::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
