// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class SoundReverbAreaTagAction : public act::ai::ActionBase {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
    static constexpr u32 kFindContainHeap = 0x030a9eb8u;
    static constexpr u32 kGetCurrentHeap = 0x030aa1acu;
    static constexpr u32 kAreaActionBaseCtor = 0x0327ee50u;
    static constexpr u32 kActionBaseDtor = 0x030eb73cu;
    static constexpr u32 kReverbInfoCtor = 0x03595580u;
    static constexpr u32 kAreaActionBaseEnter = 0x0327eeccu;
    static constexpr u32 kResetReverbInfo = 0x0359562cu;
    static constexpr u32 kGetReverbMgr = 0x0350d0c0u;
    static constexpr u32 kRegisterReverbInfo = 0x03595ac4u;
    static constexpr u32 kUnregisterReverbInfo = 0x03595b4cu;

    static SoundReverbAreaTagAction* construct(SoundReverbAreaTagAction* self, const void* param);
    static void destroy(SoundReverbAreaTagAction* self, s32 flags);
    bool init_(void* heap);
    void enter_();
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    BOTW_PAD(0x10, 0x0c);
    u8 mReverbInfo[0x2c];
    gptr<const be<f32>> mParam0;
    gptr<const be<f32>> mParam1;
    gptr<const be<f32>> mParam2;
    gptr<const be<f32>> mParam3;
    gptr<const be<f32>> mParam4;
    gptr<const be<f32>> mParam5;
    be<s32> mBufferSize;
    gptr<u8> mBufferPtr;
    be<f32> mWeights[32];
    be<u8> mFlagE8;
    BOTW_PAD(0xe9, 0x03);
    be<f32> mVal0;
    be<f32> mVal1;
    be<f32> mVal2;
    be<f32> mVal3;
    be<f32> mVal4;
    be<f32> mVal5;
};
BOTW_CHECK_SIZE(SoundReverbAreaTagAction, 0x104);
BOTW_CHECK_OFFSET(SoundReverbAreaTagAction, mReverbInfo, 0x1c);
BOTW_CHECK_OFFSET(SoundReverbAreaTagAction, mParam0, 0x48);
BOTW_CHECK_OFFSET(SoundReverbAreaTagAction, mBufferSize, 0x60);
BOTW_CHECK_OFFSET(SoundReverbAreaTagAction, mBufferPtr, 0x64);
BOTW_CHECK_OFFSET(SoundReverbAreaTagAction, mWeights, 0x68);
BOTW_CHECK_OFFSET(SoundReverbAreaTagAction, mFlagE8, 0xe8);
BOTW_CHECK_OFFSET(SoundReverbAreaTagAction, mVal0, 0xec);

SoundReverbAreaTagAction* SoundReverbAreaTagAction::construct(SoundReverbAreaTagAction* self,
                                                              const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SoundReverbAreaTagAction*>(kOperatorNew, 0x104u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAreaActionBaseCtor, self, param);
    botw::abi::call<void>(kReverbInfoCtor, self->mReverbInfo);
    auto* bytes = reinterpret_cast<u8*>(self);
    *reinterpret_cast<be<u32>*>(bytes + 0x0c) = 0x102d3990u;
    *reinterpret_cast<be<u32>*>(bytes + 0x18) = 0x102d3aa8u;
    *reinterpret_cast<be<u32>*>(bytes + 0x44) = 0x102d3b30u;
    self->mParam0 = nullptr;
    self->mParam1 = nullptr;
    self->mParam2 = nullptr;
    self->mParam3 = nullptr;
    self->mParam4 = nullptr;
    self->mParam5 = nullptr;
    self->mBufferSize = 0;
    self->mBufferPtr = nullptr;
    self->mFlagE8 = 0;
    const f32 init_val = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102d38ecu));
    self->mVal0 = init_val;
    self->mVal1 = init_val;
    self->mVal2 = init_val;
    self->mVal3 = init_val;
    self->mVal4 = init_val;
    self->mVal5 = init_val;
    return self;
#else
    (void)param;
    return self;
#endif
}

void SoundReverbAreaTagAction::destroy(SoundReverbAreaTagAction* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    auto* bytes = reinterpret_cast<u8*>(self);
    *reinterpret_cast<be<u32>*>(bytes + 0x0c) = 0x102d3990u;
    *reinterpret_cast<be<u32>*>(bytes + 0x18) = 0x102d3aa8u;
    *reinterpret_cast<be<u32>*>(bytes + 0x44) = 0x102d3b30u;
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

bool SoundReverbAreaTagAction::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    auto* h = static_cast<u8*>(heap);
    if (!h) {
        void* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
        h = botw::abi::call<u8*>(kGetCurrentHeap, heap_mgr);
    }
    const u32 vtbl = static_cast<u32>(*reinterpret_cast<const be<u32>*>(h + 0x0c));
    const u32 alloc_fn = static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl + 0x34u));
    auto* buf = botw::abi::call<u8*>(alloc_fn, h, 8u, 4u);
    if (buf) {
        *reinterpret_cast<be<u32>*>(buf) = 56u;
        buf[4] = 0;
        mBufferPtr = buf;
        mBufferSize = 1;
    } else {
        buf = mBufferPtr.get();
        if (!buf)
            return false;
    }
    *reinterpret_cast<be<u32>*>(buf) = 34u;
    return true;
#else
    (void)heap;
    return false;
#endif
}

void SoundReverbAreaTagAction::calc_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0327eed4u, this);
#endif
}

void SoundReverbAreaTagAction::enter_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kAreaActionBaseEnter, this);
    for (s32 i = 0; i < 32; ++i)
        mWeights[i] = 0.0f;
    botw::abi::call<void>(kResetReverbInfo, mReverbInfo, 0);
    if (void* mgr = botw::abi::call<void*>(kGetReverbMgr, this))
        botw::abi::call<void>(kRegisterReverbInfo, mgr, mReverbInfo);
#endif
}

void SoundReverbAreaTagAction::leave_() {
#if BOTW_GUEST_LAYOUT
    if (void* mgr = botw::abi::call<void*>(kGetReverbMgr, this))
        botw::abi::call<void>(kUnregisterReverbInfo, mgr, mReverbInfo);
#endif
}

void SoundReverbAreaTagAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    auto load_f32 = [this](gptr<const be<f32>>* out, u32 key_addr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
        botw::abi::call<void>(kGetMapUnitParamFloat, this, out, key.ptr());
    };
    load_f32(&mParam0, 0x102d3924u);
    load_f32(&mParam1, 0x102d3934u);
    load_f32(&mParam2, 0x102d395cu);
    load_f32(&mParam3, 0x102d3944u);
    load_f32(&mParam4, 0x102d3950u);
    load_f32(&mParam5, 0x102d3978u);

    if (mParam0)
        mVal0 = *mParam0;
    if (mParam1)
        mVal1 = *mParam1;
    if (mParam2)
        mVal2 = *mParam2;
    if (mParam3)
        mVal3 = *mParam3;
    if (mParam4)
        mVal4 = *mParam4;
    if (mParam5)
        mVal5 = *mParam5;
#endif
}

bool SoundReverbAreaTagAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
#if BOTW_GUEST_LAYOUT
    auto check_rtti = [type_info](u32 guard_addr, u32 info_addr, u32 vtable_addr) {
        auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
        if (*guard == 0) {
            *guard = 1;
            *botw::guest_to_host<be<u32>>(info_addr) = vtable_addr;
        }
        return botw::host_to_guest(type_info) == info_addr;
    };
    if (check_rtti(0x10490120u, 0x104940a4u, 0x102d38dcu))
        return true;
    if (check_rtti(0x10486d78u, 0x10486e2cu, 0x102d38ccu))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d38bcu))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d38acu);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x0350c090, &SoundReverbAreaTagAction::destroy);
BOTW_EXPORT(0x0350cf04, &SoundReverbAreaTagAction::construct);
BOTW_EXPORT(0x0350d000, &SoundReverbAreaTagAction::init_);
BOTW_EXPORT(0x0350d0ec, &SoundReverbAreaTagAction::enter_);
BOTW_EXPORT(0x0350d158, &SoundReverbAreaTagAction::calc_);
BOTW_EXPORT(0x0350d15c, &SoundReverbAreaTagAction::leave_);
BOTW_EXPORT(0x0350d190, &SoundReverbAreaTagAction::loadParams_);
BOTW_EXPORT(0x0350d424, &SoundReverbAreaTagAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
