// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWillBallAvoidCenterDist.h"

namespace uking::action {

void WillBallAvoidCenterDist::loadParams_() {
    botw::abi::call<void>(0x02466d68u, this); // uking::action::WillBallBase::loadParams_
    getStaticParam(&mDist_s, "Dist");
    getStaticParam(&mMaxDist_s, "MaxDist");
    getStaticParam(&mMiddleDist_s, "MiddleDist");
    getDynamicParam(&mCenterPos_d, "CenterPos");
}

bool WillBallAvoidCenterDist::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b014u, 0x1048b010u, 0x100bcd2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b000u, 0x1048b004u, 0x100bcd1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bcd0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bccfcu>>(type);
}

bool WillBallAvoidCenterDist::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02466484u, this, heap);
}
void WillBallAvoidCenterDist::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0246648cu, this, params);
}
void WillBallAvoidCenterDist::leave_() { botw::abi::tail_call<void>(0x02466d4cu, this); }

BOTW_EXPORT(0x02465928, &WillBallAvoidCenterDist::init_);
BOTW_EXPORT(0x0246592c, &WillBallAvoidCenterDist::enter_);
BOTW_EXPORT(0x024659c8, &WillBallAvoidCenterDist::leave_);
BOTW_EXPORT(0x024659cc, &WillBallAvoidCenterDist::loadParams_);

BOTW_EXPORT(0x024658d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02466430u>);
BOTW_EXPORT(0x02466250, &WillBallAvoidCenterDist::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
