// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonBeastRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100fcb90u>;
using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100fcb38u>;

struct BeastActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(BeastActorRef, 0x0c);

struct BeastLinkedTarget {
    BOTW_PAD(0x00, 0x10);
    gptr<void> mMgr{};
    be<s32> mIndex{};
    u8 mFlag{};
    u8 mPad[3]{};
};
BOTW_CHECK_OFFSET(BeastLinkedTarget, mMgr, 0x10);
BOTW_CHECK_OFFSET(BeastLinkedTarget, mIndex, 0x14);
BOTW_CHECK_OFFSET(BeastLinkedTarget, mFlag, 0x18);

struct BeastListNode {
    gptr<BeastListNode> mPrev{};
    gptr<BeastListNode> mNext{};
    gptr<BeastLinkedTarget> mEntry{};
};
BOTW_CHECK_SIZE(BeastListNode, 0x0c);

struct BeastEnemyView {
    BOTW_PAD(0x00, 0xa18);
    be<u32> mFieldA18{};
    BOTW_PAD(0xa1c, 0x1d4);
    BeastListNode mListHead{};
};
BOTW_CHECK_OFFSET(BeastEnemyView, mFieldA18, 0xa18);
BOTW_CHECK_OFFSET(BeastEnemyView, mListHead, 0xbf0);

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}
#endif

} // namespace

GanonBeastRoot* GanonBeastRoot::construct(GanonBeastRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<GanonBeastRoot*>(kOperatorNew, 0xc0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100fcd68u);

    auto* base = reinterpret_cast<u8*>(self);
    for (u32 off = 0x20u; off <= 0x28u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 f_ba0 = static_cast<u32>(botw::global_at<be<u32>, 0x100fcba0u>());
    fieldAt<be<u32>>(self, 0x2cu) = f_ba0;
    fieldAt<be<u32>>(self, 0x30u) = f_ba0;
    fieldAt<be<u32>>(self, 0x34u) = f_ba0;
    fieldAt<be<u32>>(self, 0x38u) = 0u;
    fieldAt<be<u32>>(self, 0x3cu) = 1u;
    fieldAt<be<u32>>(self, 0x40u) = f_ba0;
    fieldAt<be<u32>>(self, 0x44u) = 0u;
    fieldAt<be<u32>>(self, 0x48u) = 0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x100fcd28u;

    fieldAt<be<u32>>(self, 0x50u) = static_cast<u32>(botw::global_at<be<u32>, 0x100fcba4u>());
    fieldAt<be<u32>>(self, 0x54u) = static_cast<u32>(botw::global_at<be<u32>, 0x100fcba8u>());
    fieldAt<be<u32>>(self, 0x58u) = static_cast<u32>(botw::global_at<be<u32>, 0x100fcbacu>());
    fieldAt<be<u32>>(self, 0x5cu) = static_cast<u32>(botw::global_at<be<u32>, 0x100fcbb0u>());
    initSafeString(self, 0x60u);
    initSafeString(self, 0x68u);

    botw::abi::call<void>(0x0306ed30u, base + 0x70u);
    fieldAt<u8>(self, 0x7cu) = 0u;
    fieldAt<u8>(self, 0x7du) = 0u;
    botw::abi::call<void>(0x0306ed74u, base + 0x70u, 2u);

    for (u32 off = 0x80u; off <= 0x9cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    initSafeString(self, 0xa0u);

    botw::abi::call<void>(0x0378dca0u, base + 0xa8u);
    fieldAt<be<u32>>(self, 0xb4u) = f_ba0;
    fieldAt<be<u32>>(self, 0xb8u) = 0xffffffffu;
    fieldAt<u8>(self, 0xbcu) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void GanonBeastRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x030ea2f4u, this) != 0u) {
        if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x104637acu>()))
            botw::abi::call<void>(0x02a2fcdcu, mgr, rawPtr(mActor));
    }

    if (mFlagBC == 0u) {
        auto* enemy =
            reinterpret_cast<BeastEnemyView*>(dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u));
        if (enemy == nullptr)
            return;

        enemy->mFieldA18 = 4u;
        botw::abi::call<void>(0x02c1a924u, rawPtr(mActor));

        botw::GuestLocal<BeastActorRef> ref;
        ref->mVal4 = 0u;
        ref->mFlag8 = 0u;
        ref->mFlag0 = 0u;

        auto* head = &enemy->mListHead;
        for (auto* node = rawPtr(head->mNext); node != head; node = rawPtr(node->mNext)) {
            auto* entry = rawPtr(node->mEntry);
            if (static_cast<s32>(entry->mIndex) == -1) {
                botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), static_cast<void*>(nullptr));
            } else {
                void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(entry->mMgr));
                void* raw_target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(entry->mMgr),
                                                          static_cast<s32>(entry->mIndex),
                                                          static_cast<u32>(entry->mFlag));
                if (raw_target != nullptr) {
                    void* casted = dynamicCast<BaseActorTypeNode>(raw_target, 0xe8u);
                    botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), casted);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            }
            botw::GuestLocal<be<u32>> msg_id(0x0800002du);
            void* target_link = botw::abi::call<void*>(0x030e0414u, ref.ptr());
            botw::abi::call<void>(0x03799f3cu, enemy, target_link, msg_id.ptr(), 0u, 1u);
        }

        *rawPtr(mFlagPtr20) = 0u;
        mFlagBC = 1u;
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }

    botw::abi::call<void>(0x02b3cca0u, mSub2C, 80u, 180u);
    mFlag7C = 0u;
    mFloat50 = 30.0f;
    mFloat58 = 45.0f;
    mFlag7D = 1u;
    mFloat54 = 30.0f;
    mFloat5C = static_cast<f32>(*mFloatPtr94) + 30.0f;

    void* player = botw::abi::call<void*>(0x02b62ba8u);
    botw::abi::call<void>(0x0378dc60u, &mLinkMgrA8, player);

    botw::GuestLocal<BeastActorRef> ref;
    ref->mFlag8 = 0u;
    ref->mFlag0 = 0u;
    ref->mVal4 = 0u;

    if (static_cast<s32>(mLinkIdxAC) == -1) {
        botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), static_cast<void*>(nullptr));
    } else {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(mLinkMgrA8));
        void* raw_target =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(mLinkMgrA8), static_cast<s32>(mLinkIdxAC),
                                   static_cast<u32>(mLinkFlagB0));
        if (raw_target != nullptr) {
            void* casted = dynamicCast<BaseActorTypeNode>(raw_target, 0xe8u);
            botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), casted);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    void* pos = botw::abi::call<void*>(0x030e3a9cu, ref.ptr());
    void* vel = botw::abi::call<void*>(0x030e3b74u, ref.ptr());
    botw::abi::call<void>(0x0294e1d0u, rawPtr(mActor), &mLinkMgrA8, pos, vel);
    botw::abi::call<void>(0x02951370u, rawPtr(mActor), 0u, 0u, 0u, 1u, 0u, 1u);
    botw::abi::call<void>(0x0263812cu, this);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

bool GanonBeastRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c120u, 0x1048c11cu, 0x100fcb28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fcb18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fcb08u>>(type);
}

BOTW_EXPORT(0x02637d50, &GanonBeastRoot::construct);
BOTW_EXPORT(0x02638200, &GanonBeastRoot::enter_);
BOTW_EXPORT(0x026396f8, &GanonBeastRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
