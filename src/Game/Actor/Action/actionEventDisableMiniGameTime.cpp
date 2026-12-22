// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventDisableMiniGameTime.h"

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

struct MiniGameMgrView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mEnabled14{};
};
BOTW_CHECK_OFFSET(MiniGameMgrView, mEnabled14, 0x14);

} // namespace

bool EventDisableMiniGameTime::oneShot_() {
    auto* mgr = rawPtr(botw::global_at<gptr<MiniGameMgrView>, 0x1046d6c8u>());
    if (!mgr)
        return false;

    mgr->mEnabled14 = 0u;
    botw::abi::call<void>(0x03077310u);
    return true;
}

bool EventDisableMiniGameTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488340u, 0x10488344u, 0x1003d698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003d688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003d678u>>(type);
}

BOTW_EXPORT(0x021a20b4, &constructAction<EventDisableMiniGameTime, 0x1003d6bcu>);
BOTW_EXPORT(0x021a2118, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a216c, &EventDisableMiniGameTime::oneShot_);
BOTW_EXPORT(0x021a2480, &EventDisableMiniGameTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
