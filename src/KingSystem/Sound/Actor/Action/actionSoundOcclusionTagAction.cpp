// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class SoundOcclusionTagAction {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
    static constexpr u32 kFindContainHeap = 0x030a9eb8u;
    static constexpr u32 kAreaActionBaseCtor = 0x0327ee50u;
    static constexpr u32 kActionBaseDtor = 0x030eb73cu;
    static constexpr u32 kGetMapUnitParamString = 0x030e9be0u;

    static SoundOcclusionTagAction* construct(SoundOcclusionTagAction* self, const void* param);
    static void destroy(SoundOcclusionTagAction* self, s32 flags);
    void enter_();
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    BOTW_PAD(0x00, 0x1c);
    be<s32> mBufferSize;
    gptr<void> mBufferPtr;
    sead::SafeString mTagName;
};
BOTW_CHECK_SIZE(SoundOcclusionTagAction, 0x2c);
BOTW_CHECK_OFFSET(SoundOcclusionTagAction, mBufferSize, 0x1c);
BOTW_CHECK_OFFSET(SoundOcclusionTagAction, mBufferPtr, 0x20);
BOTW_CHECK_OFFSET(SoundOcclusionTagAction, mTagName, 0x24);

SoundOcclusionTagAction* SoundOcclusionTagAction::construct(SoundOcclusionTagAction* self,
                                                            const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SoundOcclusionTagAction*>(kOperatorNew, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAreaActionBaseCtor, self, param);
    auto* bytes = reinterpret_cast<u8*>(self);
    *reinterpret_cast<be<u32>*>(bytes + 0x0c) = 0x102d3514u;
    *reinterpret_cast<be<u32>*>(bytes + 0x18) = 0x102d3624u;
    self->mBufferSize = 0;
    self->mBufferPtr = nullptr;
    self->mTagName.mStringTop = nullptr;
    self->mTagName.mVtable = nullptr;
    return self;
#else
    (void)param;
    return self;
#endif
}

void SoundOcclusionTagAction::destroy(SoundOcclusionTagAction* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    auto* bytes = reinterpret_cast<u8*>(self);
    *reinterpret_cast<be<u32>*>(bytes + 0x0c) = 0x102d3514u;
    *reinterpret_cast<be<u32>*>(bytes + 0x18) = 0x102d3624u;
    if (void* buf = self->mBufferPtr.get()) {
        void* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
        auto* heap = botw::abi::call<u8*>(kFindContainHeap, heap_mgr, buf);
        const u32 vtbl = static_cast<u32>(*reinterpret_cast<const be<u32>*>(heap + 0x0c));
        const u32 free_fn = static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl + 0x3cu));
        botw::abi::call<void>(free_fn, heap, self->mBufferPtr.get());
        self->mBufferSize = 0;
        self->mBufferPtr = nullptr;
    }
    *reinterpret_cast<be<u32>*>(bytes + 0x18) = 0x1029e914u;
    botw::abi::call<void>(kActionBaseDtor, bytes + 4, 2);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SoundOcclusionTagAction::enter_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0327eeccu, this);
#endif
}

void SoundOcclusionTagAction::calc_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0327eed4u, this);
#endif
}

void SoundOcclusionTagAction::leave_() {}

void SoundOcclusionTagAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d34fcu));
    botw::abi::call<void>(kGetMapUnitParamString, this, &mTagName, key.ptr());
#endif
}

bool SoundOcclusionTagAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
#if BOTW_GUEST_LAYOUT
    auto check_rtti = [type_info](u32 guard_addr, u32 info_addr, u32 vtable_addr) {
        auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
        if (*guard == 0) {
            *guard = 1;
            *botw::guest_to_host<be<u32>>(info_addr) = vtable_addr;
        }
        return botw::host_to_guest(type_info) == info_addr;
    };
    if (check_rtti(0x10490118u, 0x10494098u, 0x102d34b4u))
        return true;
    if (check_rtti(0x10486d78u, 0x10486e2cu, 0x102d34a4u))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d3494u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d3484u);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x0350aabc, &SoundOcclusionTagAction::destroy);
BOTW_EXPORT(0x0350ac78, &SoundOcclusionTagAction::construct);
BOTW_EXPORT(0x0350b15c, &SoundOcclusionTagAction::enter_);
BOTW_EXPORT(0x0350b160, &SoundOcclusionTagAction::calc_);
BOTW_EXPORT(0x0350b164, &SoundOcclusionTagAction::leave_);
BOTW_EXPORT(0x0350b168, &SoundOcclusionTagAction::loadParams_);
BOTW_EXPORT(0x0350b2d0, &SoundOcclusionTagAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
