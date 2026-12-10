// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayASForTimeline.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayASForTimeline::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a094u, 0x1048a098u, 0x1008e054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x1008e044u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008e034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008e024u>>(type);
}

void PlayASForTimeline::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02357db4u, this, params);
}
void PlayASForTimeline::calc_() { botw::abi::tail_call<void>(0x023587f4u, this); }

void PlayASForTimeline::loadParams_() {
    botw::abi::call<void>(0x02358bdcu, this);
    getDynamicParam(&mClipIndex_d, "ClipIndex");
}

void PlayASForTimeline::leave_() {
    botw::abi::call<void>(0x02358b30u, this);
    auto* gval_1 = detail::readGlobalPtr(0x1046d3acu);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mClipIndex_d), 0x0);
    botw::abi::call<void>(0x031cb974u, gval_1, val_2);
}

BOTW_EXPORT(0x0235b01c, &PlayASForTimeline::leave_);
BOTW_EXPORT(0x0235b05c, &PlayASForTimeline::loadParams_);
BOTW_EXPORT(0x0235b014, &PlayASForTimeline::enter_);
BOTW_EXPORT(0x0235b018, &PlayASForTimeline::calc_);
BOTW_EXPORT(0x0235afbc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357a28u>);
BOTW_EXPORT(0x0235bb68, &PlayASForTimeline::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0235af50,
            &constructActionWithPad<PlayASForTimeline, 0x1008e264u, 0x02357934u, 0x68u>);

} // namespace uking::action
