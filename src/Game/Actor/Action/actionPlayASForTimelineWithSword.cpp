// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayASForTimelineWithSword.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayASForTimelineWithSword::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a09cu, 0x1048a0a0u, 0x1008e3d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a094u, 0x1048a098u, 0x1008e3c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x1008e3b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008e3a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008e394u>>(type);
}

void PlayASForTimelineWithSword::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0235b014u, this, params);
}

void PlayASForTimelineWithSword::loadParams_() {
    botw::abi::call<void>(0x0235b05cu, this);
    getDynamicParam(&mIsHold_d, "IsHold");
}

BOTW_EXPORT(0x0235bf78, &PlayASForTimelineWithSword::loadParams_);
BOTW_EXPORT(0x0235bd18, &PlayASForTimelineWithSword::enter_);
BOTW_EXPORT(0x0235c588, &PlayASForTimelineWithSword::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0235c6c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0235afbcu>);

BOTW_EXPORT(0x0235bcac,
            &constructActionWithPad<PlayASForTimelineWithSword, 0x1008e430u, 0x0235af50u, 0x6cu>);

} // namespace uking::action
