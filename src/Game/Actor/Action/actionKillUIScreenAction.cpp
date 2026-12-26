// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKillUIScreenAction.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

void KillUIScreenAction::loadParams_() { getDynamicParam(&mScreenName_d, "ScreenName"); }

bool KillUIScreenAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe0cu, 0x10492924u, 0x1029afc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029afb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029afa4u>>(type);
}

bool KillUIScreenAction::oneShot_() {
    constexpr u32 kUiScreenMgr = 0x1047e650u;
    constexpr u32 kFindScreenByName = 0x036097ecu;
    constexpr u32 kInvalidScreen = 0x63;
    detail::vcallAt<void>(&mScreenName_d, 0x04, 0x1c);
    const u32 screen_id =
        botw::abi::call<u32>(kFindScreenByName, detail::readPtr<const char>(&mScreenName_d, 0));
    if (screen_id != kInvalidScreen) {
        auto* screen_mgr = detail::readGlobalPtr<UiScreenMgrView>(kUiScreenMgr);
        if (void* screen = screen_mgr->getScreen(screen_id))
            detail::vcallAt<void>(screen, 0x0c, 0x34);
    }
    return true;
}

BOTW_EXPORT(0x0326a15c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326a248, &KillUIScreenAction::loadParams_);
BOTW_EXPORT(0x0326a64c, &KillUIScreenAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0326a1b0, &KillUIScreenAction::oneShot_);

} // namespace uking::action
