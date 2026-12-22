// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventIncreaseFameAction.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "botw/globals.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept {
    return static_cast<T*>(ptr);
}
#endif

struct FameGameDataMgrView {
    BOTW_PAD(0x000, 0x700);
    gptr<gptr<void>> mSubMgrPtr{};
    u8 mFlag704{};
    BOTW_PAD(0x705, 3);
};
BOTW_CHECK_OFFSET(FameGameDataMgrView, mSubMgrPtr, 0x700);
BOTW_CHECK_OFFSET(FameGameDataMgrView, mFlag704, 0x704);

} // namespace

bool EventIncreaseFameAction::oneShot_() {
    auto* gd_mgr = rawPtr(botw::global_at<gptr<FameGameDataMgrView>, 0x1046d5b0u>());
    botw::GuestLocal<be<s32>> fame(0);
    botw::GuestLocal<sead::SafeString> key(botw::global_ptr_at<const char, 0x102a50d8u>());

    void* sub_mgr = rawPtr(*rawPtr(gd_mgr->mSubMgrPtr));
    if (botw::abi::call<s32>(0x0320fadcu, sub_mgr, fame.ptr(), key.ptr(),
                             static_cast<u32>(gd_mgr->mFlag704), 1u) != 0) {
        const s32 updated = static_cast<s32>(*fame) + static_cast<s32>(*rawPtr(mValue_d));
        *fame = updated;
        botw::GuestLocal<sead::SafeString> key2(botw::global_ptr_at<const char, 0x102a50d8u>());
        if (botw::abi::call<s32>(0x0320400cu, gd_mgr, updated, key2.ptr()) != 0)
            return true;
    }
    return false;
}

void EventIncreaseFameAction::loadParams_() { getDynamicParam(&mValue_d, "Value"); }

bool EventIncreaseFameAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd70u, 0x10492c78u, 0x102a50c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a50b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a50a8u>>(type);
}

BOTW_EXPORT(0x032b2e78, &constructAction<EventIncreaseFameAction, 0x102a50f0u>);
BOTW_EXPORT(0x032b2ee4, &EventIncreaseFameAction::oneShot_);
BOTW_EXPORT(0x032b2fc8, &EventIncreaseFameAction::loadParams_);
BOTW_EXPORT(0x032b33b0, &EventIncreaseFameAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032b346c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
