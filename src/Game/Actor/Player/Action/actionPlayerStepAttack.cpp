// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStepAttack.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct StepAttackPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x83c - 0x398);
    be<u32> mFlags83c{};
    BOTW_PAD(0x840, 0x8dc - 0x840);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0x900 - 0x8e4);
    be<u8> mFlag900{};
    BOTW_PAD(0x901, 0x91c - 0x901);
    sead::SafeString mStr91c{};
    BOTW_PAD(0x924, 0x1298 - 0x924);
    gptr<void> mSub1298{};
    BOTW_PAD(0x129c, 0x1ae4 - 0x129c);
    be<f32> mField1ae4{};
    be<f32> mField1ae8{};
};
BOTW_CHECK_OFFSET(StepAttackPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(StepAttackPlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(StepAttackPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(StepAttackPlayerView, mFlag900, 0x900);
BOTW_CHECK_OFFSET(StepAttackPlayerView, mStr91c, 0x91c);
BOTW_CHECK_OFFSET(StepAttackPlayerView, mSub1298, 0x1298);
BOTW_CHECK_OFFSET(StepAttackPlayerView, mField1ae4, 0x1ae4);

struct StepAttackPair {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(StepAttackPair, 0x08);

struct StepAttackHitParam {
    be<u32> mField00{};
    be<u32> mField04{};
    be<f32> mField08{};
    be<f32> mField0c{};
    be<s32> mField10{};
    be<u8> mField14{};
    BOTW_PAD(0x15, 0x03);
    be<u32> mField18{};
    be<u32> mField1c{};
    be<u32> mField20{};
    be<u32> mField24{};
    be<u8> mField28{};
    BOTW_PAD(0x29, 0x03);
};
BOTW_CHECK_SIZE(StepAttackHitParam, 0x2c);

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

} // namespace

bool PlayerStepAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490044u, 0x104910e0u, 0x101d95ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d95bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d957cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d956cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d955cu>>(type);
}

void PlayerStepAttack::calc_() {
    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
        auto* player = reinterpret_cast<StepAttackPlayerView*>(detail::ptrOf(mActor));
        if ((static_cast<u32>(player->mFlags8dc) & 0x2u) != 0u)
            player->mFlags8dc = static_cast<u32>(player->mFlags8dc) & ~0x2u;

        const f32 zero_f = detail::readGlobal<f32>(0x101d95e8u);
        player = reinterpret_cast<StepAttackPlayerView*>(detail::ptrOf(mActor));
        player->mField1ae4 = zero_f;
        player->mField1ae8 = zero_f;

        botw::GuestLocal<sead::SafeString> target_as(
            reinterpret_cast<const char*>(detail::globalPtr(0x101d95f0u)));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
        if (safeStringsEqual(cur_as, target_as.ptr())) {
            player = reinterpret_cast<StepAttackPlayerView*>(detail::ptrOf(mActor));
            if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(player->mSub394), 0u, 0u) != 0u) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d95f8u), 1u,
                                      detail::readGlobal<f32>(0x101d95dcu));
                botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
            }
        } else {
            botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
            detail::vcallAt<void>(this, 0x0c, 0x104);
        }
    }

    auto* player = reinterpret_cast<StepAttackPlayerView*>(detail::ptrOf(mActor));
    if (static_cast<u8>(player->mFlag900) != 0)
        botw::abi::call<void>(0x02d4dfb0u, player);

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));

    botw::GuestLocal<sead::SafeString> ev_str(
        reinterpret_cast<const char*>(detail::globalPtr(0x10263a00u)));
    const auto* src_pair1 = detail::globalPtr<const StepAttackPair>(0x101d954cu);
    botw::GuestLocal<StepAttackPair> pair1{};
    pair1->mWord0 = static_cast<u32>(src_pair1->mWord0);
    pair1->mWord4 = static_cast<u32>(src_pair1->mWord4);

    player = reinterpret_cast<StepAttackPlayerView*>(detail::ptrOf(mActor));
    const f32 f_val = detail::readGlobal<f32>(0x101d95ecu);
    if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(player->mSub394), 3u, ev_str.ptr(), 0u, 0u,
                             pair1.ptr(), 1u) != 0u) {
        botw::abi::call<void>(0x02da3470u, detail::ptrOf(mActor), ev_str.ptr());
        const u32 slot = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0294d2d4u, detail::ptrOf(mActor), slot, 0u, ev_str.ptr(), 0u, 1u,
                              f_val, f_val);
    } else {
        const auto* src_pair2 = detail::globalPtr<const StepAttackPair>(0x101d9554u);
        botw::GuestLocal<StepAttackPair> pair2{};
        pair2->mWord0 = static_cast<u32>(src_pair2->mWord0);
        pair2->mWord4 = static_cast<u32>(src_pair2->mWord4);
        player = reinterpret_cast<StepAttackPlayerView*>(detail::ptrOf(mActor));
        if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(player->mSub394), 3u, 0u, 0u, 0u,
                                 pair2.ptr(), 1u) != 0u) {
            const u32 slot = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(mActor));
            botw::GuestLocal<StepAttackHitParam> hp{};
            hp->mField00 = 1u;
            hp->mField04 = 0u;
            hp->mField08 = f_val;
            hp->mField0c = f_val;
            hp->mField10 = -1;
            hp->mField14 = 0;
            hp->mField18 = 1u;
            hp->mField1c = 1u;
            hp->mField20 = 0u;
            hp->mField24 = 1u;
            hp->mField28 = 0;
            botw::abi::call<void>(0x0294cbccu, detail::ptrOf(mActor), slot, hp.ptr());
        }
    }

    player = reinterpret_cast<StepAttackPlayerView*>(detail::ptrOf(mActor));
    if ((static_cast<u32>(player->mFlags83c) & 0x01000000u) == 0u)
        return;

    if (botw::abi::call<u32>(0x02de4280u, detail::ptrOf(player->mSub1298), 3u) == 0u) {
        player = reinterpret_cast<StepAttackPlayerView*>(detail::ptrOf(mActor));
        player->mFlags83c = static_cast<u32>(player->mFlags83c) & ~0x01000000u;
    }

    const auto* src_pair3 = detail::globalPtr<const StepAttackPair>(0x101d9544u);
    botw::GuestLocal<StepAttackPair> pair3{};
    pair3->mWord0 = static_cast<u32>(src_pair3->mWord0);
    pair3->mWord4 = static_cast<u32>(src_pair3->mWord4);
    player = reinterpret_cast<StepAttackPlayerView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(player->mSub394), 55u, 0u, 0u, 0u,
                             pair3.ptr(), 1u) != 0u) {
        player = reinterpret_cast<StepAttackPlayerView*>(detail::ptrOf(mActor));
        if (botw::abi::call<u32>(0x02de4280u, detail::ptrOf(player->mSub1298), 3u) != 0u)
            detail::setFinished(this);
    }
}

void PlayerStepAttack::loadParams_() { getStaticParam(&mJumpHeight_s, "JumpHeight"); }

bool PlayerStepAttack::isChangeable() const { return static_cast<u8>(mChangeable) != 0; }

BOTW_EXPORT(0x02cdc150, &PlayerStepAttack::calc_);
BOTW_EXPORT(0x02cdca18, &PlayerStepAttack::isChangeable);
BOTW_EXPORT(0x02cdc580, &PlayerStepAttack::loadParams_);
BOTW_EXPORT(0x02cdc884, &PlayerStepAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdc9c4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cdbeb4, &constructActionWithPad<PlayerStepAttack, 0x101d961cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
