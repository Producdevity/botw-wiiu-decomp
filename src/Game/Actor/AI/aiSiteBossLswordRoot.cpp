// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSiteBossLswordRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using LswordEnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10156908u>;
using LswordActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101568c8u>;

struct LswordLinkData {
    gptr<void> mBase{};
    be<s32> mIndex{};
    u8 mFlag8{};
};
BOTW_CHECK_OFFSET(LswordLinkData, mBase, 0x0);
BOTW_CHECK_OFFSET(LswordLinkData, mIndex, 0x4);
BOTW_CHECK_OFFSET(LswordLinkData, mFlag8, 0x8);

struct LswordLinkEntry {
    BOTW_PAD(0x0, 0x10);
    LswordLinkData mLink{};
};
BOTW_CHECK_OFFSET(LswordLinkEntry, mLink, 0x10);

struct LswordListNode {
    gptr<LswordListNode> mPrev{};
    gptr<LswordListNode> mNext{};
    gptr<LswordLinkEntry> mEntry{};
};
BOTW_CHECK_OFFSET(LswordListNode, mNext, 0x4);
BOTW_CHECK_OFFSET(LswordListNode, mEntry, 0x8);

struct LswordEnemyView {
    BOTW_PAD(0x0, 0xbf0);
    LswordListNode mHead{};
};
BOTW_CHECK_OFFSET(LswordEnemyView, mHead, 0xbf0);

struct LswordActorRefLocal {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(LswordActorRefLocal, 0xc);

void releasePartActor(void* parts_mgr, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key_check(sead::SafeString::fromGuestAddr(key_addr));
    void* link_check = botw::abi::call<void*>(0x031271f0u, parts_mgr, key_check.ptr());
    if (!botw::abi::call<bool>(0x0378da88u, link_check))
        return;

    botw::GuestLocal<LswordActorRefLocal> ref;
    ref->mFlag8 = 0u;
    ref->mVal4 = 0u;
    ref->mFlag0 = 0u;

    botw::GuestLocal<sead::SafeString> key_lookup(sead::SafeString::fromGuestAddr(key_addr));
    auto* link = botw::abi::call<LswordLinkData*>(0x031271f0u, parts_mgr, key_lookup.ptr());
    if (static_cast<s32>(link->mIndex) != -1) {
        void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
        void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                              static_cast<s32>(link->mIndex), link->mFlag8);
        if (target != nullptr) {
            target = dynamicCast<LswordActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (mgr != nullptr)
            botw::abi::call<void>(0x030bb69cu, mgr);
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    }
    botw::abi::call<void>(0x030e0984u, ref.ptr(), 0u);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

void removePartLink(void* parts_mgr, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<void>(0x03126cb0u, parts_mgr, key.ptr());
}

} // namespace

void SiteBossLswordRoot::destroy(SiteBossLswordRoot* self, u32 flags) {
    if (self == nullptr)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x10156c28u);
#endif

    auto* enemy = reinterpret_cast<LswordEnemyView*>(
        dynamicCast<LswordEnemyTypeNode>(rawPtr(self->mActor), 0xe8u));
    if (enemy != nullptr) {
        void* parts_mgr = &enemy->mHead;
        releasePartActor(parts_mgr, 0x10156928u);
        releasePartActor(parts_mgr, 0x10156964u);
        releasePartActor(parts_mgr, 0x10156934u);
        releasePartActor(parts_mgr, 0x1015694cu);
        removePartLink(parts_mgr, 0x10156928u);
        removePartLink(parts_mgr, 0x10156964u);
        removePartLink(parts_mgr, 0x10156934u);
        removePartLink(parts_mgr, 0x1015694cu);
    }

    botw::abi::call<void>(0x028c5388u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

void SiteBossLswordRoot::loadParams_() {
    botw::abi::call<void>(0x028c65a8u, this); // uking::ai::SiteBossRoot::loadParams_
    getStaticParam(&mFireBallAttackPower_s, "FireBallAttackPower");
    getStaticParam(&mFireBallMinDamage_s, "FireBallMinDamage");
    getStaticParam(&mBigFireBallAttackPower_s, "BigFireBallAttackPower");
    getStaticParam(&mBigFireBallMinDamage_s, "BigFireBallMinDamage");
    getStaticParam(&mWearFlameAttackPower_s, "WearFlameAttackPower");
    getStaticParam(&mWearFlameMinDamage_s, "WearFlameMinDamage");
    getStaticParam(&mBigFireBallScaleTime0_s, "BigFireBallScaleTime0");
    getStaticParam(&mBigFireBallScaleMax_s, "BigFireBallScaleMax");
    getStaticParam(&mBigFireBallScaleTime1_s, "BigFireBallScaleTime1");
    getStaticParam(&mBigFireBallMoveSpeed0_s, "BigFireBallMoveSpeed0");
    getStaticParam(&mBigFireBallMoveSpeed1_s, "BigFireBallMoveSpeed1");
    getStaticParam(&mBigFireBallPosOffset_s, "BigFireBallPosOffset");
    getStaticParam(&mBigFireBallRotOffset_s, "BigFireBallRotOffset");
}

void SiteBossLswordRoot::leave_() {
    botw::abi::call<void>(0x028c63c0u, this);
    if (!botw::abi::call<bool>(0x030ea31cu, this))
        return;

    auto* enemy =
        reinterpret_cast<LswordEnemyView*>(dynamicCast<LswordEnemyTypeNode>(rawPtr(mActor), 0xe8u));
    if (enemy == nullptr)
        return;

    auto* head = &enemy->mHead;
    for (auto* node = rawPtr(head->mNext); node != head; node = rawPtr(node->mNext)) {
        auto* link = &rawPtr(node->mEntry)->mLink;
        if (!botw::abi::call<bool>(0x0378db34u, link))
            continue;
        botw::GuestLocal<LswordActorRefLocal> ref;
        ref->mFlag8 = 0u;
        ref->mVal4 = 0u;
        ref->mFlag0 = 0u;
        if (static_cast<s32>(link->mIndex) != -1) {
            void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
            void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                                  static_cast<s32>(link->mIndex), link->mFlag8);
            if (target != nullptr) {
                target = dynamicCast<LswordActorTypeNode>(target, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
            }
            if (mgr != nullptr)
                botw::abi::call<void>(0x030bb69cu, mgr);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }
        if (botw::abi::call<bool>(0x030e0790u, ref.ptr(), 0u))
            botw::abi::call<void>(0x030e0bd0u, ref.ptr(), 0u);
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }
}

bool SiteBossLswordRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db18u, 0x1048db1cu, 0x101568b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dae0u, 0x1048dae4u, 0x101568a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10156898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10156888u>>(type);
}

BOTW_EXPORT(0x028baf48, &SiteBossLswordRoot::destroy);
BOTW_EXPORT(0x028bc1f8, &SiteBossLswordRoot::leave_);
BOTW_EXPORT(0x028bc3bc, &SiteBossLswordRoot::loadParams_);

BOTW_EXPORT(0x028bc924, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028bc974, &SiteBossLswordRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
