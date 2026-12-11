// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkTimerForceResetCondition.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

void ForkTimerForceResetCondition::loadParams_() {
    botw::abi::call<void>(0x02225540u, this); // base::loadParams_
    getStaticParam(&mResetCondition_s, "ResetCondition");
}

bool ForkTimerForceResetCondition::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e4cu, 0x10488e50u, 0x1005ace0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881a0u, 0x104881a4u, 0x1005acd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488198u, 0x1048819cu, 0x1005acc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1005acb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005aca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005ac90u>>(type);
}

bool ForkTimerForceResetCondition::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02225984u, this, heap);
}
void ForkTimerForceResetCondition::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02225988u, this, params);
}

void ForkTimerForceResetCondition::calc_() {
    botw::abi::call<void>(0x02225a20u, this);
    if (static_cast<f32>(mTimer18) > 0.0f) {
        return;
    }
    auto* enemy =
        dynamicCastActor<void, 0x10485ce0u, 0x10485ce4u, 0x1005ad00u>(detail::ptrOf(mActor));
    if (!enemy) {
        return;
    }
    const s32 cond = static_cast<s32>(*detail::ptrOf(mResetCondition_s));
    if (cond < 0) {
        detail::vcallAt<void>(enemy, 0xe8, 0x4b4);
    } else {
        detail::vcallAt<void>(enemy, 0xe8, 0x4ac, cond);
    }
}

void ForkTimerForceResetCondition::leave_() { botw::abi::tail_call<void>(0x02225aacu, this); }

BOTW_EXPORT(0x02225d64, &ForkTimerForceResetCondition::init_);
BOTW_EXPORT(0x02225d68, &ForkTimerForceResetCondition::enter_);
BOTW_EXPORT(0x02225d6c, &ForkTimerForceResetCondition::calc_);
BOTW_EXPORT(0x02225e58, &ForkTimerForceResetCondition::leave_);
BOTW_EXPORT(0x02225e5c, &ForkTimerForceResetCondition::loadParams_);

BOTW_EXPORT(0x02225d10, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022254ecu>);
BOTW_EXPORT(0x02226074, &ForkTimerForceResetCondition::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02225ca4,
            &constructActionWithPad<ForkTimerForceResetCondition, 0x1005ad38u, 0x0222547cu, 0x14u>);

} // namespace uking::action
