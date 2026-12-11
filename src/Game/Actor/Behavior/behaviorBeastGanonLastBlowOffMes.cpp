// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorBeastGanonLastBlowOffMes.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorEventLinkView {
    BOTW_PAD(0x00, 0x330);
    gptr<void> mEventLink;
};
BOTW_CHECK_OFFSET(ActorEventLinkView, mEventLink, 0x330);

struct RefObjView {
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x04, 0x10);
    be<s32> mRefCount;
};
BOTW_CHECK_OFFSET(RefObjView, mVtable, 0x00);
BOTW_CHECK_OFFSET(RefObjView, mRefCount, 0x14);

struct ActorLinkView {
    gptr<void> mHolder;
    be<s32> mActorId;
    u8 mFlag;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorLinkView, 0x0c);

struct ActorVtblView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActorVtblView, mVtable, 0xe8);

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

void BeastGanonLastBlowOffMes::destroy(BeastGanonLastBlowOffMes* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, &self->mMessageObj, 2u);
    botw::abi::call<void>(0x029dc8e8u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool BeastGanonLastBlowOffMes::init_(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x029dc93cu, this, heap) == 0)
        return false;
    const auto* actor =
        reinterpret_cast<const ActorEventLinkView*>(static_cast<const void*>(mActor));
    botw::abi::call<void>(0x0398863cu, &mMessageLink, static_cast<void*>(actor->mEventLink),
                          &mXZBaseNode);
#else
    (void)heap;
#endif
    return true;
}

void BeastGanonLastBlowOffMes::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029dc944u, this);

    botw::GuestLocal<ActorAccessLocal> acc;
    acc->mLocked = 0;
    acc->mProc = gptr<void>::from_raw(0u);
    acc->mFlag = 0;

    const auto* link = botw::abi::call<const ActorLinkView*>(0x02b62ba8u);
    if (static_cast<s32>(link->mActorId) == -1) {
        botw::abi::call<void>(0x031f9dc0u, acc.ptr(), static_cast<void*>(nullptr));
    } else {
        auto* lock = botw::abi::call<void*>(0x0378d87cu, static_cast<void*>(link->mHolder));
        auto* actor = botw::abi::call<ActorVtblView*>(
            0x0378d8dcu, static_cast<void*>(link->mHolder), static_cast<s32>(link->mActorId),
            static_cast<u32>(link->mFlag));
        if (actor) {
            auto* guard = botw::guest_to_host<be<u32>>(0x10485cd8u);
            auto* rtti = botw::guest_to_host<be<u32>>(0x10485cdcu);
            if (static_cast<u32>(*guard) == 0u) {
                *guard = 1u;
                *rtti = 0x10179460u;
            }
            const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
            if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
                actor = nullptr;
            botw::abi::call<void>(0x031f9dc0u, acc.ptr(), actor);
        }
        if (lock)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    if (botw::abi::call<s32>(0x02d3be6cu, acc.ptr()) != 0 && mShouldTrigger != 0u) {
        const auto* vtable = static_cast<const be<u32>*>(static_cast<const void*>(mVtable));
        const u32 trigger_fn = static_cast<u32>(vtable[0x84u / 4u]);
        botw::abi::call<void>(trigger_fn, this);
    }
    botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
#endif
}

void BeastGanonLastBlowOffMes::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029dc94cu, this);
    getStaticParam(&mDistXZ, "DistXZ");
    getStaticParam(&mSubsY, "SubsY");
    getStaticParam(&mFrontAngle, "FrontAngle");
    getStaticParam(&mXZBaseNode, "XZBaseNode");
#endif
}

bool BeastGanonLastBlowOffMes::updateForPreDelete() {
#if BOTW_GUEST_LAYOUT
    if (mAtvUnitHolder) {
        auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
        auto* obj = static_cast<RefObjView*>(mAtvUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x10179470u;
        }
        if (obj) {
            const u32 check_fn = static_cast<u32>(obj->mVtable[3]);
            if (botw::abi::call<s32>(check_fn, obj, rtti) == 0)
                obj = nullptr;
        }
        if (obj) {
            s32 ref = static_cast<s32>(obj->mRefCount);
            if (ref > 0) {
                --ref;
                obj->mRefCount = ref;
                if (ref <= 0) {
                    *mAtvUnitHolder = gptr<void>::from_raw(0u);
                    const u32 dtor_fn = static_cast<u32>(obj->mVtable[7]);
                    botw::abi::call<void>(dtor_fn, obj, 3);
                }
            }
        }
        mAtvUnitHolder = gptr<gptr<void>>::from_raw(0u);
    }
#endif
    return true;
}

BOTW_EXPORT(0x029b09bc, &BeastGanonLastBlowOffMes::destroy);
BOTW_EXPORT(0x029b0a1c, &BeastGanonLastBlowOffMes::init_);
BOTW_EXPORT(0x029b0a84, &BeastGanonLastBlowOffMes::calc);
BOTW_EXPORT(0x029b0bd0, &BeastGanonLastBlowOffMes::loadParams);
BOTW_EXPORT(0x029b1418, &BeastGanonLastBlowOffMes::updateForPreDelete);

} // namespace uking::behavior
