// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPartsMagneFollowRatioChanger.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::behavior {

namespace detail = uking::action::detail;

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorVtblView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActorVtblView, mVtable, 0xe8);

struct ActorLinkView {
    gptr<void> mHolder;
    be<s32> mActorId;
    u8 mFlag;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorLinkView, 0x0c);

struct ActorAccessLocal {
    u8 mLocked;
    BOTW_PAD(0x01, 3);
    gptr<void> mProc;
    u8 mFlag;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorAccessLocal, 0x0c);

void sendRatioChange(PartsMagneFollowRatioChanger* self, ksys::act::Actor* actor_raw,
                     sead::SafeString* parts_name, void* msg_buf, be<f32>* msg_ratio,
                     const be<f32>* ratio_ptr, bool use_default) {
    auto* guard1 = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti1 = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard1) == 0u) {
        *guard1 = 1u;
        *rtti1 = 0x1017f0e4u;
    }
    (void)self;
    if (!actor_raw)
        return;

    auto* actor = reinterpret_cast<ActorVtblView*>(static_cast<void*>(actor_raw));
    const u32 check_actor_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_actor_fn, actor, rtti1) == 0)
        return;

    auto* parts_mgr = reinterpret_cast<u8*>(actor) + 0xbf0u;
    auto* link = botw::abi::call<ActorLinkView*>(0x031271f0u, parts_mgr, parts_name);
    if (botw::abi::call<s32>(0x0378db34u, link) == 0)
        return;

    botw::GuestLocal<ActorAccessLocal> acc;
    acc->mLocked = 0;
    acc->mProc = gptr<void>::from_raw(0u);
    acc->mFlag = 0;

    if (static_cast<s32>(link->mActorId) == -1) {
        botw::abi::call<void>(0x031f9dc0u, acc.ptr(), static_cast<void*>(nullptr));
    } else {
        auto* lock = botw::abi::call<void*>(0x0378d87cu, static_cast<void*>(link->mHolder));
        auto* target = botw::abi::call<ActorVtblView*>(
            0x0378d8dcu, static_cast<void*>(link->mHolder), static_cast<s32>(link->mActorId),
            static_cast<u32>(link->mFlag));
        if (target) {
            auto* guard2 = botw::guest_to_host<be<u32>>(0x10485cd8u);
            auto* rtti2 = botw::guest_to_host<be<u32>>(0x10485cdcu);
            if (static_cast<u32>(*guard2) == 0u) {
                *guard2 = 1u;
                *rtti2 = 0x1017f084u;
            }
            const u32 check_target_fn = static_cast<u32>(target->mVtable[3]);
            if (botw::abi::call<s32>(check_target_fn, target, rtti2) == 0)
                target = nullptr;
            botw::abi::call<void>(0x031f9dc0u, acc.ptr(), target);
        }
        if (lock)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    if (botw::abi::call<s32>(0x030e742cu, acc.ptr()) != 0) {
        *msg_ratio = use_default ? 1.0f : static_cast<f32>(*ratio_ptr);
        botw::abi::call<void>(0x02b38a6cu, msg_buf, link, 1u);
    }
    botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
}
#endif
} // namespace

PartsMagneFollowRatioChanger*
PartsMagneFollowRatioChanger::construct(PartsMagneFollowRatioChanger* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<PartsMagneFollowRatioChanger*>(detail::allocObject(0x34u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x030ff6a0u, self, arg);
    detail::writeField<u32>(self, 0x10, 0x1017f11cu);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x10263910u);

    const u32 actor_addr = detail::readField<u32>(self, 0x00);
    detail::writeField<u32>(self, 0x20, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x24, 0x080000b1u);
    detail::writeField<u8>(self, 0x28, 0u);
    detail::writeField<u32>(self, 0x2c, 0x1017f0acu);
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x1017f0f4u));
    return self;
}

void PartsMagneFollowRatioChanger::calc() {
#if BOTW_GUEST_LAYOUT
    sendRatioChange(this, mActor.get(), &mPartsName, reinterpret_cast<u8*>(this) + 0x20u,
                    &mMsgRatio, mRatio.get(), false);
#endif
}

void PartsMagneFollowRatioChanger::leave() {
#if BOTW_GUEST_LAYOUT
    sendRatioChange(this, mActor.get(), &mPartsName, reinterpret_cast<u8*>(this) + 0x20u,
                    &mMsgRatio, mRatio.get(), true);
#endif
}

BOTW_EXPORT(0x029cd178, &PartsMagneFollowRatioChanger::construct);
BOTW_EXPORT(0x029cd2d0, &PartsMagneFollowRatioChanger::calc);
BOTW_EXPORT(0x029cd488, &PartsMagneFollowRatioChanger::leave);

} // namespace uking::behavior
