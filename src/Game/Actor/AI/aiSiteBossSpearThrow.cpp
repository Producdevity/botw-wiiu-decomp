// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSpearThrow.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10159e18u>;
using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10159e58u>;
using BossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10159e68u>;

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0c);

struct ActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(ActorLinkData, 0x0c);

struct EnemyLinkView {
    BOTW_PAD(0x0, 0xbf0);
    be<u32> subBf0;
};
BOTW_CHECK_OFFSET(EnemyLinkView, subBf0, 0xbf0);

struct BossFlagView {
    BOTW_PAD(0x0, 0x1904);
    be<u8> savedFlag;
    be<u8> pad1905;
    be<u8> curFlag;
    be<u8> prevFlag;
};
BOTW_CHECK_OFFSET(BossFlagView, savedFlag, 0x1904);
BOTW_CHECK_OFFSET(BossFlagView, curFlag, 0x1906);
BOTW_CHECK_OFFSET(BossFlagView, prevFlag, 0x1907);

} // namespace

void SiteBossSpearThrow::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* enemy =
        reinterpret_cast<EnemyLinkView*>(dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u));
    if (enemy != nullptr) {
        botw::GuestLocal<sead::SafeString> link_name(rodataStr<0x10159f20u>("Spear"));
        const u32 link = botw::abi::call<u32>(0x031271f0u, &enemy->subBf0, link_name.ptr());
        if (botw::abi::call<u32>(0x0378da88u, link) != 1u) {
            botw::abi::call<void>(0x028d8dfcu, this);
            botw::abi::call<void>(0x028d8e5cu, this);
            mTimerA = 30.0f;
            mTimerC = -1.0f;
            mTimerB = 30.0f;
        } else {
            botw::abi::call<void>(0x028d8e6cu, this, 0u);
        }
    }

    auto* boss = reinterpret_cast<BossFlagView*>(dynamicCast<BossTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss != nullptr) {
        const u8 cur = boss->curFlag;
        if (static_cast<u8>(boss->savedFlag) == 0u) {
            boss->savedFlag = 1u;
            boss->prevFlag = static_cast<u8>(boss->curFlag);
        }
        boss->curFlag = static_cast<u8>(cur | 1u);
    }
}

void SiteBossSpearThrow::leave_() {
    if (static_cast<u32>(mSub38) != 0u || mFlag3C != 0u)
        botw::abi::call<void>(0x0378c734u, &mSub38);

    if (botw::abi::call<u32>(0x030ea31cu, this) != 0u) {
        auto* enemy =
            reinterpret_cast<EnemyLinkView*>(dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u));
        if (enemy != nullptr) {
            botw::GuestLocal<ActorLinkLocal> ref{};
            ref->acquired = 0u;
            ref->flag = 0u;
            ref->actor = 0u;

            botw::GuestLocal<sead::SafeString> link_name(rodataStr<0x10159f50u>("Spear"));
            auto* link =
                botw::abi::call<ActorLinkData*>(0x031271f0u, &enemy->subBf0, link_name.ptr());
            if (static_cast<s32>(link->handleId) != -1) {
                void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
                void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr),
                                                      static_cast<s32>(link->handleId),
                                                      static_cast<u32>(link->handleFlag));
                if (target != nullptr) {
                    target = dynamicCast<ActorTypeNode>(target, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            } else {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
            }

            if (static_cast<u32>(ref->actor) != 0u) {
                if (botw::abi::call<u32>(0x030e0facu, ref.ptr()) != 0u)
                    botw::abi::call<void>(0x030e0bd0u, ref.ptr(), 0u);
            }
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        }
    }

    auto* boss = reinterpret_cast<BossFlagView*>(dynamicCast<BossTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss != nullptr && static_cast<u8>(boss->savedFlag) != 0u) {
        boss->savedFlag = 0u;
        boss->curFlag = static_cast<u8>(boss->prevFlag);
    }
}

void SiteBossSpearThrow::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtMnDamage_s, "AtMnDamage");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mThrowActorName_s, "ThrowActorName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossSpearThrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db78u, 0x1048db7cu, 0x10159e08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10159df8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10159de8u>>(type);
}

bool SiteBossSpearThrow::isChangeable() const { return true; }

BOTW_EXPORT(0x028d8fb0, &SiteBossSpearThrow::enter_);
BOTW_EXPORT(0x028d94d0, &SiteBossSpearThrow::leave_);
BOTW_EXPORT(0x028d9738, &SiteBossSpearThrow::loadParams_);

BOTW_EXPORT(0x028da054, &SiteBossSpearThrow::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028da110, &SiteBossSpearThrow::isChangeable);

} // namespace uking::ai
