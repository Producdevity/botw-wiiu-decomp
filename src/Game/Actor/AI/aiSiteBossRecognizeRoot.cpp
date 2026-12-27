// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossRecognizeRoot.h"

#include <cstring>

#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void SiteBossRecognizeRoot::loadParams_() {
    botw::abi::call<void>(0x0271dcc4u, this); // uking::ai::LastBossRecognizeRoot::loadParams_
    getStaticParam(&mIgnoreWaprDistMax_s, "IgnoreWaprDistMax");
    getStaticParam(&mIsCheckChildDevice_s, "IsCheckChildDevice");
    getStaticParam(&mIgnoreWarpDistRetFromDamage_s, "IgnoreWarpDistRetFromDamage");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
}

bool SiteBossRecognizeRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0271d588u, this, heap);
}

void SiteBossRecognizeRoot::leave_() { botw::abi::call<void>(0x0271dcc0u, this); }

bool SiteBossRecognizeRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db48u, 0x1048db4cu, 0x10157964u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c8d4u, 0x1048c8d8u, 0x10157954u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10157944u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10157934u>>(type);
}

void SiteBossRecognizeRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr uking::actor::RuntimeType kSiteBossType{0x10487aa4u, 0x10487aa0u, 0x101579b4u};
    constexpr u32 kLastBossRecognizeRootEnter = 0x0271d7f0u;
    constexpr s32 kChangeToDamage = 0x144;
    constexpr s32 kSiteBossFlags = 0xf00;
    constexpr u32 kSiteBossFlag_Damaged = 0x8000;
    constexpr u32 kActorFlag_Battle = 0x2000000;
    (void)params;
    const auto* boss =
        uking::actor::dynamicCast<uking::actor::ActorView, kSiteBossType>(detail::ptrOf(mActor));
    if (boss != nullptr && (boss->mFlags & kActorFlag_Battle) != 0u &&
        (detail::readField<u32>(boss, kSiteBossFlags) & kSiteBossFlag_Damaged) != 0u) {
        detail::vcallAt<void>(this, 0x0c, kChangeToDamage);
    } else {
        botw::abi::call<void>(kLastBossRecognizeRootEnter, this);
    }
}

void SiteBossRecognizeRoot::calc_() {
    constexpr uking::actor::RuntimeType kSiteBossType{0x10487aa4u, 0x10487aa0u, 0x101579b4u};
    constexpr u32 kAiIsCurrentChildAddr = 0x037b82e8u;
    constexpr s32 kSiteBossFlags = 0xf00;

    botw::abi::call<void>(0x0271d8fcu, this);
    botw::abi::call<void>(0x028c1cb8u, this);

    if (const auto* boss = uking::actor::dynamicCast<uking::actor::ActorView, kSiteBossType>(
            detail::ptrOf(mActor));
        boss != nullptr) {
        auto* child = vcallGetCurrentChild();
        const u8 val = static_cast<u8>((detail::readField<u32>(boss, kSiteBossFlags) & 1u) ^ 1u);
        botw::GuestLocal<be<bool>> flag;
        std::memcpy(flag.ptr(), &val, 1);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10157a00u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x028c2e00u});
        child->setDynamicParamImpl<0x028c2facu>(flag.ptr(), key.ptr(), pmf.ptr());
    }

    botw::GuestLocal<sead::SafeString> child_79cc(sead::SafeString::fromGuestAddr(0x101579ccu));
    if (botw::abi::call<u32>(kAiIsCurrentChildAddr, this, child_79cc.ptr()) == 0u) {
        botw::GuestLocal<sead::SafeString> child_7a14(sead::SafeString::fromGuestAddr(0x10157a14u));
        if (botw::abi::call<u32>(kAiIsCurrentChildAddr, this, child_7a14.ptr()) != 0u) {
            if (vcallGetCurrentChild() != nullptr) {
                auto* child = vcallGetCurrentChild();
                if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
                    botw::abi::call<void>(0x0271d5d8u, this);
                    botw::abi::call<void>(0x028c1eb8u, this);
                    return;
                }
            }
        } else {
            botw::GuestLocal<sead::SafeString> child_79dc(
                sead::SafeString::fromGuestAddr(0x101579dcu));
            if (botw::abi::call<u32>(kAiIsCurrentChildAddr, this, child_79dc.ptr()) != 0u) {
                if (auto* boss2 = uking::actor::dynamicCast<uking::actor::ActorView, kSiteBossType>(
                        detail::ptrOf(mActor));
                    boss2 != nullptr) {
                    detail::writeField<u32>(boss2, kSiteBossFlags,
                                            detail::readField<u32>(boss2, kSiteBossFlags) |
                                                0x20000u);
                }
                auto* child = vcallGetCurrentChild();
                if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
                    setFailed();
                    botw::abi::call<void>(0x028c1eb8u, this);
                    return;
                }
            } else {
                auto* actor = actor::actorView(mActor);
                botw::GuestLocal<sead::Vector3f> pos;
                detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
                detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
                detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));
                botw::abi::call<void>(0x03078ad0u, pos.ptr());

                botw::GuestLocal<sead::Vector3f> target_pos;
                botw::abi::call<void>(0x0271d688u, this, target_pos.ptr());
                botw::abi::call<void>(0x029505e4u, detail::ptrOf(mActor), target_pos.ptr());

                botw::GuestLocal<sead::SafeString> child_79c4(
                    sead::SafeString::fromGuestAddr(0x101579c4u));
                if (botw::abi::call<u32>(kAiIsCurrentChildAddr, this, child_79c4.ptr()) != 0u) {
                    auto* child = vcallGetCurrentChild();
                    const u8 val = static_cast<u8>(botw::abi::call<u32>(0x028c1da0u, this) ^ 1u);
                    botw::GuestLocal<be<bool>> flag;
                    std::memcpy(flag.ptr(), &val, 1);
                    botw::GuestLocal<sead::SafeString> key(
                        sead::SafeString::fromGuestAddr(0x10157a30u));
                    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(
                        ksys::act::ai::GhsPmf{0, -1, 0x028c2e00u});
                    child->setDynamicParamImpl<0x028c2facu>(flag.ptr(), key.ptr(), pmf.ptr());
                }
            }
        }
    }

    botw::abi::call<void>(0x028c1eb8u, this);
}

BOTW_EXPORT(0x028c2410, &SiteBossRecognizeRoot::loadParams_);

BOTW_EXPORT(0x028c1b74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0271d534u>);
BOTW_EXPORT(0x028c1bc8, &SiteBossRecognizeRoot::init_);
BOTW_EXPORT(0x028c240c, &SiteBossRecognizeRoot::leave_);
BOTW_EXPORT(0x028c30f8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028c3140, &SiteBossRecognizeRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028c1bcc, &SiteBossRecognizeRoot::enter_);
BOTW_EXPORT(0x028c1f44, &SiteBossRecognizeRoot::calc_);

} // namespace uking::ai
