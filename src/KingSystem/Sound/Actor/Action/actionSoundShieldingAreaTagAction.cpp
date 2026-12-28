// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "botw/globals.h"

namespace ksys::snd {

struct SoundShieldingHandle {
    BOTW_PAD(0x00, 0x228);
    be<f32> mAttenuation;
    BOTW_PAD(0x22c, 0x44);
    be<u8> mActive;
    be<u8> mInitialized;
};
BOTW_CHECK_OFFSET(SoundShieldingHandle, mAttenuation, 0x228);
BOTW_CHECK_OFFSET(SoundShieldingHandle, mActive, 0x270);
BOTW_CHECK_OFFSET(SoundShieldingHandle, mInitialized, 0x271);

class SoundShieldingAreaTagAction {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kGetCurrentHeap = 0x030aa1acu;
    static constexpr u32 kActionBaseDtor = 0x030eb73cu;
    static constexpr u32 kAreaActionBaseCtor = 0x0327ee50u;
    static constexpr u32 kAreaActionBaseEnter = 0x0327eeccu;
    static constexpr u32 kAreaActionBaseCalc = 0x0327eed4u;
    static constexpr u32 kInitAreaParams = 0x0350d944u;
    static constexpr u32 kCheckShieldingHandle = 0x03580de8u;
    static constexpr u32 kInitShieldingHandle = 0x03580d9cu;
    static constexpr u32 kAcquireShieldingHandle = 0x03581950u;
    static constexpr u32 kReleaseShieldingHandle = 0x03581ef8u;
    static constexpr u32 kIsInsideArea = 0x0350dbd8u;
    static constexpr u32 kGetMapUnitParam0 = 0x030ea03cu;
    static constexpr u32 kGetMapUnitParam1 = 0x030ea0ccu;

    static SoundShieldingAreaTagAction* construct(SoundShieldingAreaTagAction* self,
                                                  const void* param);
    static void destroy(SoundShieldingAreaTagAction* self, s32 flags);
    bool init_(void* heap);
    void enter_();
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    gptr<u8> mActor;
    BOTW_PAD(0x04, 0x18);
    gptr<const f32> mAttenuation;
    gptr<const s32> mPriority;
    be<s32> mBufferCount;
    gptr<u8> mBufferPtr;
    be<f32> mFloatArray[16];
    be<f32> mAttenuationValue;
    be<u32> mField70;
    gptr<SoundShieldingHandle> mHandle;
};
BOTW_CHECK_SIZE(SoundShieldingAreaTagAction, 0x78);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mAttenuation, 0x1c);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mPriority, 0x20);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mBufferCount, 0x24);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mBufferPtr, 0x28);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mFloatArray, 0x2c);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mAttenuationValue, 0x6c);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mField70, 0x70);
BOTW_CHECK_OFFSET(SoundShieldingAreaTagAction, mHandle, 0x74);

SoundShieldingAreaTagAction*
SoundShieldingAreaTagAction::construct(SoundShieldingAreaTagAction* self, const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SoundShieldingAreaTagAction*>(
            kOperatorNew, static_cast<u32>(sizeof(SoundShieldingAreaTagAction)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAreaActionBaseCtor, self, param);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d3bc8u;
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x18) = 0x102d3cd8u;
    self->mAttenuation = nullptr;
    self->mPriority = nullptr;
    self->mBufferCount = 0;
    self->mBufferPtr = nullptr;
    self->mField70 = 0u;
    self->mHandle = nullptr;
    const f32 init_val = *botw::guest_to_host<const be<f32>>(0x102d3b88u);
    self->mAttenuationValue = init_val;
    for (s32 i = 0; i < 16; ++i)
        self->mFloatArray[i] = init_val;
    return self;
#else
    (void)param;
    return self;
#endif
}

void SoundShieldingAreaTagAction::destroy(SoundShieldingAreaTagAction* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d3bc8u;
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x18) = 0x102d3cd8u;
    u8* snd_mgr = botw::global_at<gptr<u8>, 0x1047c390u>();
    void* sub = *reinterpret_cast<gptr<void>*>(snd_mgr + 0x54);
    botw::abi::call<void>(kReleaseShieldingHandle, sub, self->mHandle.get());
    self->mHandle = nullptr;
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x18) = 0x1029e914u;
    botw::abi::call<void>(kActionBaseDtor, reinterpret_cast<u8*>(self) + 4, 2);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool SoundShieldingAreaTagAction::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    if (!heap)
        heap = botw::abi::call<void*>(kGetCurrentHeap,
                                      botw::global_at<gptr<void>, 0x1046c8b0u>().get());
    const u32 heap_vtbl =
        reinterpret_cast<gptr<const void>*>(reinterpret_cast<u8*>(heap) + 0x0c)->raw();
    const u32 alloc_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x34u);
    u8* buf = botw::abi::call<u8*>(alloc_fn, heap, 8u, 4);
    if (buf) {
        *reinterpret_cast<be<u32>*>(buf) = 56u;
        buf[4] = 0u;
        mBufferPtr = buf;
        mBufferCount = 1;
    }
    if (!mBufferPtr)
        return false;
    *reinterpret_cast<be<u32>*>(mBufferPtr.get()) = 34u;

    u8* sub_actor = *reinterpret_cast<gptr<u8>*>(mActor.get() + 0x4fc);
    if (!sub_actor) {
        const u8* g = botw::global_at<gptr<u8>, 0x1047c2b8u>();
        return g[0x2d] != 0u;
    }
    const s32 id = *reinterpret_cast<const be<s32>*>(sub_actor + 0x34);
    if (id == -1)
        return false;

    u8* snd_mgr = botw::global_at<gptr<u8>, 0x1047c390u>();
    void* sub = *reinterpret_cast<gptr<void>*>(snd_mgr + 0x54);
    SoundShieldingHandle* h =
        botw::abi::call<SoundShieldingHandle*>(kAcquireShieldingHandle, sub, id);
    mHandle = h;
    if (static_cast<u8>(h->mInitialized) == 0u) {
        botw::abi::call<void>(kInitShieldingHandle, h);
        botw::abi::call<void>(kInitAreaParams, this);
    }
    return true;
#else
    (void)heap;
    return true;
#endif
}

void SoundShieldingAreaTagAction::enter_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kAreaActionBaseEnter, this);
    if (botw::abi::call<s32>(kCheckShieldingHandle, mHandle.get()) == 0)
        mHandle->mActive = 1;
#endif
}

void SoundShieldingAreaTagAction::calc_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kAreaActionBaseCalc, this);
    if (botw::abi::call<bool>(kIsInsideArea, this))
        mHandle->mAttenuation = mAttenuationValue;
    else
        mHandle->mAttenuation = 0.0f;
#endif
}

void SoundShieldingAreaTagAction::leave_() { mHandle->mActive = 0; }

void SoundShieldingAreaTagAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key0(sead::SafeString::fromGuestAddr(0x102d3b98u));
    botw::abi::call<void>(kGetMapUnitParam0, this, &mAttenuation, key0.ptr());
    botw::GuestLocal<sead::SafeString> key1(sead::SafeString::fromGuestAddr(0x102d3ba8u));
    botw::abi::call<void>(kGetMapUnitParam1, this, &mPriority, key1.ptr());
#endif
}

bool SoundShieldingAreaTagAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
#if BOTW_GUEST_LAYOUT
    auto check_rtti = [type_info](u32 guard_addr, u32 info_addr, u32 vtable_addr) {
        auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
        if (*guard == 0) {
            *guard = 1;
            *botw::guest_to_host<be<u32>>(info_addr) = vtable_addr;
        }
        return botw::host_to_guest(type_info) == info_addr;
    };
    if (check_rtti(0x10486d7cu, 0x104940d8u, 0x102d3b78u))
        return true;
    if (check_rtti(0x10486d78u, 0x10486e2cu, 0x102d3b68u))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d3b58u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d3b48u);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x0350d520, &SoundShieldingAreaTagAction::destroy);
BOTW_EXPORT(0x0350d880, &SoundShieldingAreaTagAction::construct);
BOTW_EXPORT(0x0350da6c, &SoundShieldingAreaTagAction::init_);
BOTW_EXPORT(0x0350db90, &SoundShieldingAreaTagAction::enter_);
BOTW_EXPORT(0x0350dbfc, &SoundShieldingAreaTagAction::calc_);
BOTW_EXPORT(0x0350dc54, &SoundShieldingAreaTagAction::leave_);
BOTW_EXPORT(0x0350dc64, &SoundShieldingAreaTagAction::loadParams_);
BOTW_EXPORT(0x0350de00, &SoundShieldingAreaTagAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
