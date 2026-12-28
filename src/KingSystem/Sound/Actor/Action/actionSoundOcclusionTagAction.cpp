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
    bool init_(sead::Heap* heap);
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

bool SoundOcclusionTagAction::init_(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    const auto* current_tag = botw::abi::call<const sead::SafeString*>(0x0338c620u, this);

    auto strings_equal = [](const sead::SafeString* lhs, u32 rhs_guest_addr) -> bool {
        botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::fromGuestAddr(rhs_guest_addr));
        lhs->callAssureTermination();
        lhs->callAssureTermination();
        const char* const lhs_str = lhs->mStringTop;
        rhs->callAssureTermination();
        const char* const rhs_str = rhs->mStringTop;
        if (lhs_str == rhs_str)
            return true;
        const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
        for (u32 i = 0; i < 0x80001u; ++i) {
            if (lhs_str[i] != rhs_str[i])
                return false;
            if (static_cast<u8>(lhs_str[i]) == nul)
                return true;
        }
        return false;
    };

    const bool is_single = strings_equal(current_tag, 0x102d34c8u) ||
                           strings_equal(current_tag, 0x102d34e4u) ||
                           strings_equal(current_tag, 0x102d34d4u);

    auto alloc_from_heap = [](sead::Heap* h, u32 size, u32 align) -> u8* {
        if (!h) {
            void* heap_mgr = *botw::global_ptr_at<gptr<void>, kHeapMgrInstance>();
            h = botw::abi::call<sead::Heap*>(0x030aa1acu, heap_mgr);
        }
        const u32 vtbl = static_cast<u32>(
            *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(h) + 0x0c));
        const u32 alloc_fn = static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl + 0x34u));
        return botw::abi::call<u8*>(alloc_fn, h, size, align);
    };

    if (is_single) {
        u8* buf = alloc_from_heap(heap, 8u, 4u);
        if (buf) {
            buf[4] = 0;
            *reinterpret_cast<be<u32>*>(buf) = 0x38u;
            mBufferPtr = buf;
            mBufferSize = 1;
        } else {
            buf = static_cast<u8*>(static_cast<void*>(mBufferPtr));
        }
        if (!buf)
            return false;
        *reinterpret_cast<be<u32>*>(buf) = 0x22u;
        *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(this) + 0x28) = 0u;
        return true;
    }

    {
        botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::fromGuestAddr(0x102d34f0u));
        current_tag->callAssureTermination();
        current_tag->callAssureTermination();
        const char* const lhs_str = current_tag->mStringTop;
        rhs->callAssureTermination();
        const char* const rhs_str = rhs->mStringTop;
        if (lhs_str != rhs_str) {
            const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
            bool matched = false;
            for (u32 i = 0; i < 0x80001u; ++i) {
                if (lhs_str[i] != rhs_str[i])
                    return true;
                if (static_cast<u8>(lhs_str[i]) == nul) {
                    matched = true;
                    break;
                }
            }
            if (!matched)
                return true;
        }
    }

    u8* buf = alloc_from_heap(heap, 0x28u, 4u);
    if (buf) {
        for (u32 i = 0; i < 5u; ++i) {
            const u32 offset = i * 8u;
            u8* elem = buf + offset;
            if (elem) {
                elem[4] = static_cast<u8>(offset);
                *reinterpret_cast<be<u32>*>(elem) = 0x38u;
            }
        }
        mBufferPtr = buf;
        mBufferSize = 5;
    } else {
        buf = static_cast<u8*>(static_cast<void*>(mBufferPtr));
    }
    if (!buf)
        return false;

    *reinterpret_cast<be<u32>*>(buf) = 0x20u;
    for (u32 i = 1; i < 5u; ++i) {
        u8* elem = static_cast<u8*>(static_cast<void*>(mBufferPtr));
        if (static_cast<u32>(static_cast<s32>(mBufferSize)) > i)
            elem += i * 8u;
        *reinterpret_cast<be<u32>*>(elem) = 0x20u + i;
    }
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(this) + 0x28) = 1u;
    return true;
#else
    (void)heap;
    return false;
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
BOTW_EXPORT(0x0350ad14, &SoundOcclusionTagAction::init_);
BOTW_EXPORT(0x0350b15c, &SoundOcclusionTagAction::enter_);
BOTW_EXPORT(0x0350b160, &SoundOcclusionTagAction::calc_);
BOTW_EXPORT(0x0350b164, &SoundOcclusionTagAction::leave_);
BOTW_EXPORT(0x0350b168, &SoundOcclusionTagAction::loadParams_);
BOTW_EXPORT(0x0350b2d0, &SoundOcclusionTagAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
