// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiLastBossNormalWarpRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using WarpEnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1011cc68u>;
using WarpActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1011cc38u>;
using WarpBossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x1011cc78u>;

struct WarpLinkData {
    gptr<void> mBase{};
    be<s32> mIndex{};
    u8 mFlag8{};
};
BOTW_CHECK_OFFSET(WarpLinkData, mBase, 0x0);
BOTW_CHECK_OFFSET(WarpLinkData, mIndex, 0x4);
BOTW_CHECK_OFFSET(WarpLinkData, mFlag8, 0x8);

struct WarpLinkEntry {
    BOTW_PAD(0x0, 0x10);
    WarpLinkData mLink{};
};
BOTW_CHECK_OFFSET(WarpLinkEntry, mLink, 0x10);

struct WarpListNode {
    gptr<WarpListNode> mPrev{};
    gptr<WarpListNode> mNext{};
    gptr<WarpLinkEntry> mEntry{};
};
BOTW_CHECK_OFFSET(WarpListNode, mNext, 0x4);
BOTW_CHECK_OFFSET(WarpListNode, mEntry, 0x8);

struct WarpEnemyView {
    BOTW_PAD(0x0, 0xbf0);
    WarpListNode mHead{};
};
BOTW_CHECK_OFFSET(WarpEnemyView, mHead, 0xbf0);

struct WarpBossView {
    BOTW_PAD(0x0, 0xec4);
    be<u32> mFieldEC4{};
};
BOTW_CHECK_OFFSET(WarpBossView, mFieldEC4, 0xec4);

struct WarpActorRefLocal {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(WarpActorRefLocal, 0xc);

} // namespace

void LastBossNormalWarpRoot::leave_() {
    if (static_cast<u8>(*rawPtr(mIsReturnHome_d)) != 0u &&
        static_cast<u8>(*rawPtr(mIsKeepDisableDraw_s)) == 0u) {
        const f32 val = static_cast<f32>(botw::global_at<be<f32>, 0x1011ccbcu>());
        const u32 sync = *reinterpret_cast<const u8*>(rawPtr(mIsPartsWarpEffectSync_d));
        botw::abi::call<void>(0x024770c0u, rawPtr(mActor), sync, val);
        const u32 sync2 = *reinterpret_cast<const u8*>(rawPtr(mIsPartsWarpEffectSync_d));
        botw::abi::call<void>(0x02476efcu, rawPtr(mActor), 0u, sync2);
        virtualCall<void>(this, 0x0cu, 37u);
        return;
    }

    auto* enemy =
        reinterpret_cast<WarpEnemyView*>(dynamicCast<WarpEnemyTypeNode>(rawPtr(mActor), 0xe8u));
    if (enemy != nullptr) {
        auto* head = &enemy->mHead;
        for (auto* node = rawPtr(head->mNext); node != head; node = rawPtr(node->mNext)) {
            auto* link = &rawPtr(node->mEntry)->mLink;
            if (!botw::abi::call<bool>(0x0378da88u, link))
                continue;
            botw::GuestLocal<WarpActorRefLocal> ref;
            ref->mFlag8 = 0u;
            ref->mVal4 = 0u;
            ref->mFlag0 = 0u;
            if (static_cast<s32>(link->mIndex) != -1) {
                void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
                void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                                      static_cast<s32>(link->mIndex), link->mFlag8);
                if (target != nullptr) {
                    target = dynamicCast<WarpActorTypeNode>(target, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                }
                if (mgr != nullptr)
                    botw::abi::call<void>(0x030bb69cu, mgr);
            } else {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
            }
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        }
    }

    auto* boss =
        reinterpret_cast<WarpBossView*>(dynamicCast<WarpBossTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss != nullptr) {
        boss->mFieldEC4 = 0u;
        botw::abi::call<void>(0x024890b8u, boss);
    }
}

void LastBossNormalWarpRoot::loadParams_() {
    getStaticParam(&mIsKeepDisableDraw_s, "IsKeepDisableDraw");
    getStaticParam(&mSleepPartsActorName_s, "SleepPartsActorName");
    getDynamicParam(&mIsReturnHome_d, "IsReturnHome");
    getDynamicParam(&mIsForceWarp_d, "IsForceWarp");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LastBossNormalWarpRoot::init_(sead::Heap* heap) { return true; }

bool LastBossNormalWarpRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8c4u, 0x1048c8c8u, 0x1011cc28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011cc18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011cc08u>>(type);
}

bool LastBossNormalWarpRoot::isChangeable() const { return false; }

BOTW_EXPORT(0x0271b7d4, &LastBossNormalWarpRoot::leave_);
BOTW_EXPORT(0x0271ba3c, &LastBossNormalWarpRoot::loadParams_);

BOTW_EXPORT(0x0271b528, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0271b57c, &LastBossNormalWarpRoot::init_);
BOTW_EXPORT(0x0271cda8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0271cdf0, &LastBossNormalWarpRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0271ceac, &LastBossNormalWarpRoot::isChangeable);

} // namespace uking::ai
