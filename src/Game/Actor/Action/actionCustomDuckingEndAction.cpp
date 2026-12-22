#include "Game/Actor/Action/actionCustomDuckingEndAction.h"

#include "botw/globals.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept {
    return static_cast<T*>(ptr);
}
#endif

struct SoundDuckingMgrView {
    BOTW_PAD(0x00, 0x4c);
    gptr<void> mTarget4c{};
};
BOTW_CHECK_OFFSET(SoundDuckingMgrView, mTarget4c, 0x4c);

} // namespace

bool CustomDuckingEndAction::oneShot_() {
    auto* mgr = rawPtr(botw::global_at<gptr<SoundDuckingMgrView>, 0x1047c390u>());
    botw::abi::call<void>(0x0357530cu, rawPtr(mgr->mTarget4c));
    return true;
}

bool CustomDuckingEndAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fce4u, 0x10493fd8u, 0x102d0f80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d0f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d0f60u>>(type);
}

BOTW_EXPORT(0x034fd700, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x034fd754, &CustomDuckingEndAction::oneShot_);
BOTW_EXPORT(0x034fd8b4, &CustomDuckingEndAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
