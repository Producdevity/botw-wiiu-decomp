// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenClockTime.h"
#include "Game/Actor/Action/actorCastView.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OpenClockTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fb4u, 0x10489fb8u, 0x1008b30cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b2fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b2ecu>>(type);
}

bool OpenClockTime::oneShot_() {
    constexpr u32 kUiScreenMgr = 0x1047e650u;
    constexpr u32 kClockScreen = 0x1c;
    botw::abi::call<void>(0x03080a14u, kClockScreen);
    auto* screen_mgr = detail::readGlobalPtr<UiScreenMgrView>(kUiScreenMgr);
    if (void* screen = screen_mgr->getScreen(kClockScreen))
        detail::vcallAt<void>(screen, 0x0c, 0x2c);
    return true;
}

BOTW_EXPORT(0x023464b4, &constructAction<OpenClockTime, 0x1008b330u>);
BOTW_EXPORT(0x02346518, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023468ac, &OpenClockTime::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0234656c, &OpenClockTime::oneShot_);

} // namespace uking::action
