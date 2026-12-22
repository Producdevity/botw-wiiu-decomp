// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventRollbackQuestAction.h"

#include "botw/globals.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept {
    return static_cast<T*>(ptr);
}
#endif

} // namespace

bool EventRollbackQuestAction::oneShot_() {
    void* quest_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046ff38u>());
    if (quest_mgr != nullptr) {
        const u8 nul = *botw::global_ptr_at<const u8, 0x10263a00u>();
        if (static_cast<u8>(mStepName_d.cstr()[0]) != nul) {
            botw::abi::call<void>(0x034e1a1cu, quest_mgr, &mQuestName_d, &mStepName_d, 0);
            return true;
        }
    }
    return false;
}

void EventRollbackQuestAction::loadParams_() {
    getDynamicParam(&mQuestName_d, "QuestName");
    getDynamicParam(&mStepName_d, "StepName");
}

bool EventRollbackQuestAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd98u, 0x10492ca4u, 0x102a62a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a6298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a6288u>>(type);
}

BOTW_EXPORT(0x032b8fd8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b902c, &EventRollbackQuestAction::oneShot_);
BOTW_EXPORT(0x032b90a4, &EventRollbackQuestAction::loadParams_);
BOTW_EXPORT(0x032b95dc, &EventRollbackQuestAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
