// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

struct SoundProxyActor {
    BOTW_PAD(0x00, 0x4fc);
    be<u32> mSoundId;
};
BOTW_CHECK_OFFSET(SoundProxyActor, mSoundId, 0x4fc);

struct SoundProxyObject {
    BOTW_PAD(0x00, 0x564);
    be<u32> mActorSoundId;
};
BOTW_CHECK_OFFSET(SoundProxyObject, mActorSoundId, 0x564);

struct SoundProxySubObject {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mVtable;
};
BOTW_CHECK_OFFSET(SoundProxySubObject, mVtable, 0x0c);

class SoundProxyRootAction : public act::ai::ActionBase {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
    static constexpr u32 kExpHeapTryCreate = 0x030a5fa0u;
    static constexpr u32 kActionCtor = 0x0379468cu;
    static constexpr u32 kVtableAddr = 0x102d37acu;
    static constexpr u32 kCleanup = 0x0350b448u;
    static constexpr u32 kUpdateProxy = 0x0350bda8u;
    static constexpr u32 kStopSound = 0x035960f4u;
    static constexpr u32 kReleaseProxy = 0x035963a4u;
    static constexpr u32 kActionBaseDtor = 0x030eb73cu;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;

    static SoundProxyRootAction* construct(SoundProxyRootAction* self, const InitArg& arg);
    static void destroy(SoundProxyRootAction* self, s32 flags);
    bool init_(void* heap);
    void enter_();
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    u8 mActive;
    BOTW_PAD(0x11, 0x03);
    gptr<SoundProxyObject> mProxy;
    gptr<SoundProxySubObject> mSubObj;
    be<u32> mField1c;
    gptr<void> mParam;
};
BOTW_CHECK_SIZE(SoundProxyRootAction, 0x24);
BOTW_CHECK_OFFSET(SoundProxyRootAction, mActive, 0x10);
BOTW_CHECK_OFFSET(SoundProxyRootAction, mProxy, 0x14);
BOTW_CHECK_OFFSET(SoundProxyRootAction, mSubObj, 0x18);
BOTW_CHECK_OFFSET(SoundProxyRootAction, mField1c, 0x1c);
BOTW_CHECK_OFFSET(SoundProxyRootAction, mParam, 0x20);

SoundProxyRootAction* SoundProxyRootAction::construct(SoundProxyRootAction* self,
                                                      const InitArg& arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SoundProxyRootAction*>(
            kOperatorNew, static_cast<u32>(sizeof(SoundProxyRootAction)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kActionCtor, self, &arg);
    self->mProxy = nullptr;
    self->mVtable = botw::guest_to_host<const void>(kVtableAddr);
    self->mActive = 0;
    self->mField1c = 0u;
    self->mParam = nullptr;
    self->mSubObj = nullptr;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void SoundProxyRootAction::destroy(SoundProxyRootAction* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    self->mVtable = botw::guest_to_host<const void>(kVtableAddr);
    botw::abi::call<void>(kCleanup, self);
    if (self->mSubObj) {
        const u32 fn =
            *botw::guest_to_host<be<u32>>(static_cast<u32>(self->mSubObj->mVtable) + 0x24u);
        botw::abi::call<void>(fn, self->mSubObj.get());
        self->mSubObj = nullptr;
    }
    if (self->mParam) {
        botw::abi::call<void>(kOperatorDelete, self->mParam.get());
        self->mParam = nullptr;
    }
    botw::abi::call<void>(kActionBaseDtor, reinterpret_cast<u8*>(self) + 4, 2);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool SoundProxyRootAction::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    mActive = 0;
    auto* actor = reinterpret_cast<u8*>(mActor.get());
    if (!actor)
        return false;
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x102d3700u));
    auto* sub = botw::abi::call<SoundProxySubObject*>(kExpHeapTryCreate, 552u, name.ptr(), heap, 4u,
                                                      1u, 0u);
    mSubObj = sub;
    if (!sub)
        return false;

    auto* guard = botw::guest_to_host<be<u32>>(0x10486df4u);
    auto* info = botw::guest_to_host<be<u32>>(0x1049409cu);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *info = 0x102d36f0u;
    }
    const u32 vtbl = static_cast<u32>(*reinterpret_cast<const be<u32>*>(actor + 0xe8));
    const u32 check_fn = static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl + 0x0cu));
    SoundProxyObject* proxy = (botw::abi::call<u32>(check_fn, actor, info) != 0u)
                                  ? reinterpret_cast<SoundProxyObject*>(actor)
                                  : nullptr;
    mProxy = proxy;
    if (!proxy)
        return false;

    auto* param = botw::abi::call<be<u32>*>(kOperatorNewHeap, 8u, heap, 4u);
    if (param) {
        param[1] = 0u;
        param[0] = 0u;
    }
    mParam = param;
    return true;
#else
    (void)heap;
    return false;
#endif
}

void SoundProxyRootAction::enter_() {
#if BOTW_GUEST_LAYOUT
    if (mActor) {
        auto* actor = reinterpret_cast<SoundProxyActor*>(mActor.get());
        mProxy->mActorSoundId = actor->mSoundId;
    }
    botw::abi::call<void>(kUpdateProxy, this);
    mActive = 1;
#endif
}

void SoundProxyRootAction::calc_() {
#if BOTW_GUEST_LAYOUT
    if (mActive == 0)
        return;
    botw::abi::call<void>(kUpdateProxy, this);
#endif
}

void SoundProxyRootAction::leave_() {
#if BOTW_GUEST_LAYOUT
    mActive = 0;
    if (mParam && mProxy)
        botw::abi::call<void>(kStopSound, mProxy.get(), mParam.get(), -1);
    botw::abi::call<void>(kCleanup, this);
    if (mProxy)
        botw::abi::call<void>(kReleaseProxy, mProxy.get());
#endif
}

bool SoundProxyRootAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
#if BOTW_GUEST_LAYOUT
    const auto check_rtti = [type_info](u32 guard_addr, u32 info_addr, u32 vtbl_addr) -> bool {
        auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
        auto* info = botw::guest_to_host<be<u32>>(info_addr);
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *info = vtbl_addr;
        }
        return botw::host_to_guest(type_info) == info_addr;
    };
    if (check_rtti(0x1049011cu, 0x104940a0u, 0x102d36d0u))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d36c0u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d36b0u);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x0350b3cc, &SoundProxyRootAction::construct);
BOTW_EXPORT(0x0350b4a8, &SoundProxyRootAction::destroy);
BOTW_EXPORT(0x0350b550, &SoundProxyRootAction::init_);
BOTW_EXPORT(0x0350be28, &SoundProxyRootAction::enter_);
BOTW_EXPORT(0x0350be78, &SoundProxyRootAction::calc_);
BOTW_EXPORT(0x0350be88, &SoundProxyRootAction::leave_);
BOTW_EXPORT(0x0350bfd4, &SoundProxyRootAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
