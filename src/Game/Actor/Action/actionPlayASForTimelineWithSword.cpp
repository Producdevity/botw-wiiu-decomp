// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayASForTimelineWithSword.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct SwordStateView {
    BOTW_PAD(0x00, 0x0c);
    be<u8> mFlag0c{};
};
BOTW_CHECK_OFFSET(SwordStateView, mFlag0c, 0x0c);

} // namespace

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

void PlayASForTimelineWithSword::leave_() {
    botw::abi::call<void>(0x0235b01cu, this);
    if (auto* sub =
            dynamicCastActor<void, 0x10486330u, 0x10486334u, 0x1008e404u>(detail::ptrOf(mActor))) {
        const u8 isHold = *reinterpret_cast<const u8*>(detail::ptrOf(mIsHold_d));
        auto* swordState = detail::vcallAt<SwordStateView*>(sub, 0xe8, 0x314);
        swordState->mFlag0c = isHold != 0 ? 1u : 0u;
    }
}

void PlayASForTimelineWithSword::loadParams_() {
    botw::abi::call<void>(0x0235b05cu, this);
    getDynamicParam(&mIsHold_d, "IsHold");
}

BOTW_EXPORT(0x0235bf78, &PlayASForTimelineWithSword::loadParams_);
BOTW_EXPORT(0x0235bd18, &PlayASForTimelineWithSword::enter_);
BOTW_EXPORT(0x0235bea0, &PlayASForTimelineWithSword::leave_);
BOTW_EXPORT(0x0235c588, &PlayASForTimelineWithSword::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0235c6c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0235afbcu>);

BOTW_EXPORT(0x0235bcac,
            &constructActionWithPad<PlayASForTimelineWithSword, 0x1008e430u, 0x0235af50u, 0x6cu>);

} // namespace uking::action
