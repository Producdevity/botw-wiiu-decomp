// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorBreakIceBlockAtAttackHit.h"

namespace uking::behavior {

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

struct AttackHitView {
    BOTW_PAD(0x00, 0x34);
    ActorLinkView mLink;
};
BOTW_CHECK_OFFSET(AttackHitView, mLink, 0x34);

struct ActorAccessLocal {
    u8 mLocked;
    BOTW_PAD(0x01, 3);
    gptr<void> mProc;
    u8 mFlag;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorAccessLocal, 0x0c);
#endif
} // namespace

void BreakIceBlockAtAttackHit::calc() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x02c19940u, static_cast<void*>(mActor)) == 0)
        return;

    const s32 count = botw::abi::call<s32>(0x02c1998cu, static_cast<void*>(mActor));
    for (s32 i = 0; i < count; ++i) {
        auto* hit = botw::abi::call<AttackHitView*>(0x02c19904u, static_cast<void*>(mActor), i);
        if (!hit)
            continue;
        if (botw::abi::call<s32>(0x0339488cu, &hit->mLink, 0x0f42c303u) == 0)
            continue;

        botw::GuestLocal<ActorAccessLocal> acc;
        acc->mLocked = 0;
        acc->mProc = gptr<void>::from_raw(0u);
        acc->mFlag = 0;

        if (static_cast<s32>(hit->mLink.mActorId) == -1) {
            botw::abi::call<void>(0x031f9dc0u, acc.ptr(), static_cast<void*>(nullptr));
        } else {
            auto* lock =
                botw::abi::call<void*>(0x0378d87cu, static_cast<void*>(hit->mLink.mHolder));
            auto* target = botw::abi::call<ActorVtblView*>(
                0x0378d8dcu, static_cast<void*>(hit->mLink.mHolder),
                static_cast<s32>(hit->mLink.mActorId), static_cast<u32>(hit->mLink.mFlag));
            if (target) {
                auto* guard = botw::guest_to_host<be<u32>>(0x10485cd8u);
                auto* rtti = botw::guest_to_host<be<u32>>(0x10485cdcu);
                if (static_cast<u32>(*guard) == 0u) {
                    *guard = 1u;
                    *rtti = 0x1017981cu;
                }
                const u32 check_fn = static_cast<u32>(target->mVtable[3]);
                if (botw::abi::call<s32>(check_fn, target, rtti) == 0)
                    target = nullptr;
                botw::abi::call<void>(0x031f9dc0u, acc.ptr(), target);
            }
            if (lock)
                botw::abi::call<void>(0x030bb69cu, lock);
        }

        botw::GuestLocal<be<u32>> msg_type(0x08000004u);
        auto* receiver = botw::abi::call<void*>(0x030e0414u, acc.ptr());
        botw::abi::call<void>(0x03799f3cu, static_cast<void*>(mActor), receiver, msg_type.ptr(),
                              static_cast<void*>(nullptr), 1u);
        botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
    }
#endif
}

BOTW_EXPORT(0x029b2350, &BreakIceBlockAtAttackHit::calc);

} // namespace uking::behavior
