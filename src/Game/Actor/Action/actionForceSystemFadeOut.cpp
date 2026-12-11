// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceSystemFadeOut.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

void ForceSystemFadeOut::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* screen = dynamicCastUiScreen<void, 0x10486f70u, 0x10486f74u, 0x1000e038u>(78u);
    if (!screen)
        return;
    if (botw::abi::call<u32>(0x03a3e880u, screen) == 0 &&
        botw::abi::call<u32>(0x03a3e8acu, screen) == 0) {
        mFadeStarted = 0;
        detail::setFinished(this);
        return;
    }
    detail::vcallAt<void>(screen, 0x0c, 0x34, 0xffffffffu);
    mFadeStarted = 1;
}

void ForceSystemFadeOut::calc_() {
    if (static_cast<u8>(mFadeStarted) == 0) {
        detail::setFinished(this);
        return;
    }
    if (auto* screen = dynamicCastUiScreen<void, 0x10486f70u, 0x10486f74u, 0x1000e038u>(78u)) {
        if (botw::abi::call<u32>(0x03a3e4dcu, screen) != 0) {
            detail::setFinished(this);
        }
    }
}

bool ForceSystemFadeOut::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f84u, 0x10486f88u, 0x1000e008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000dff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000dfe8u>>(type);
}

BOTW_EXPORT(0x0207bc24, &ForceSystemFadeOut::enter_);
BOTW_EXPORT(0x0207bbc8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207bd34, &ForceSystemFadeOut::calc_);
BOTW_EXPORT(0x0207bee4, &ForceSystemFadeOut::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
