// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiActorName.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

/// Table with the screen for every type of actor.
struct ActorTypeScreen {
    BOTW_PAD(0x00, 0x08);
    be<u32> mScreenId;
};
BOTW_CHECK_SIZE(ActorTypeScreen, 0x0c);

u32 getScreenId(u32 actor_type) {
    constexpr u32 kScreenNum = 0x104a901cu;
    constexpr u32 kScreens = 0x104a9020u;
    const auto* screens = detail::readGlobalPtr<const ActorTypeScreen>(kScreens);
    return screens[actor_type < detail::readGlobal<u32>(kScreenNum) ? actor_type : 0].mScreenId;
}

} // namespace

void EventPlayUiActorName::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mActorType_d, "ActorType");
    getDynamicParam(&mActorName_d, "ActorName");
}

bool EventPlayUiActorName::init_(sead::Heap* heap) { return true; }

bool EventPlayUiActorName::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048841cu, 0x10488420u, 0x1003f994u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003f984u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003f974u>>(type);
}

void EventPlayUiActorName::leave_() {
    constexpr s32 kHideActorName = 0x264;
    mScreen = nullptr;
    const u32 screen_id = getScreenId(static_cast<u32>(static_cast<s32>(*mActorType_d)));
    if (auto* screen = dynamicCastUiScreen<void, 0x10486700u, 0x10486f80u, 0x1003f9b4u>(screen_id))
        detail::vcallAt<void>(screen, 0x0c, kHideActorName);
}

BOTW_EXPORT(0x021aefd4, &EventPlayUiActorName::loadParams_);

BOTW_EXPORT(0x021aea18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021aea6c, &EventPlayUiActorName::init_);
BOTW_EXPORT(0x021aff28, &EventPlayUiActorName::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021aeef4, &EventPlayUiActorName::leave_);

} // namespace uking::action
