// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSquatWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SquatWaitPlayerView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mSub388{};
    BOTW_PAD(0x38c, 0x08);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x1700 - 0x398);
    be<u32> mField1700{};
};
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mSub388, 0x388);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mField1700, 0x1700);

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

void PlayerSquatWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    auto set_flag = [this](s32 offset, u32 bit) {
        void* actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, offset, detail::readField<u32>(actor, offset) | bit);
    };

    set_flag(0x8dc, 0x1u);
    set_flag(0x8dc, 0x08000000u);
    set_flag(0x8dc, 0x10000000u);
    set_flag(0x8dc, 0x4u);
    set_flag(0x8e4, 0x00040000u);
    set_flag(0x8e0, 0x4u);
    set_flag(0x8e4, 0x10u);
    set_flag(0x8e0, 0x200u);
    set_flag(0x8e4, 0x20u);
    set_flag(0x8e4, 0x40u);
    set_flag(0x8e4, 0x00400000u);
    set_flag(0x8e4, 0x4000u);

    auto matches_as = [this](u32 str_addr) {
        botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(str_addr));
        auto* actor = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        const auto* cur = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(actor->mSub394), 0u, 0u);
        return safeStringsEqual(cur, key.ptr());
    };

    const bool is_squat_as = matches_as(0x101d9044u) || matches_as(0x101d905cu) ||
                             matches_as(0x101d906cu) || matches_as(0x101d907cu);

    const u32 default_wait_bits = detail::readGlobal<u32>(0x101d903cu);
    const f32 blend_time = detail::readGlobal<f32>(0x101d9040u);
    void* player = detail::ptrOf(mActor);
    if (is_squat_as) {
        detail::writeField<u32>(player, 0x1300, default_wait_bits);
        detail::writeField<f32>(player, 0x1304, blend_time);
        detail::writeField<u32>(player, 0x12fc, default_wait_bits);
    } else {
        const u32 wait_time_bits = detail::readField<u32>(detail::ptrOf(mWaitTime_s), 0x0);
        detail::writeField<f32>(player, 0x1304, blend_time);
        detail::writeField<u32>(player, 0x12fc, wait_time_bits);
        detail::writeField<u32>(player, 0x1300, wait_time_bits);
    }

    const bool use_alt = detail::vcallAt<u32>(player, 0xe8, 0xb3c) != 0u ||
                         detail::vcallAt<u32>(player, 0xe8, 0x59c) == 0u ||
                         (detail::readField<u32>(player, 0x83c) & 0x40000000u) != 0u;

    player = detail::ptrOf(mActor);
    const char* anim_name = detail::globalPtr<const char>(0x101d905cu);
    if (use_alt && ((detail::readField<u32>(player, 0x840) & 0x100u) == 0u ||
                    detail::readField<u8>(player, 0x901) != 0u)) {
        anim_name = detail::globalPtr<const char>(0x101d9050u);
    }

    botw::abi::call<void>(0x02d4ad40u, player, anim_name, 1u, blend_time);

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1ae4, default_wait_bits);
    detail::writeField<u32>(player, 0x1ae8, default_wait_bits);

    player = detail::ptrOf(mActor);
    if ((detail::readField<u32>(player, 0x840) & 0x100u) == 0u ||
        detail::readField<u8>(player, 0x901) != 0u) {
        botw::abi::call<void>(0x02da2460u, player);
    }

    player = detail::ptrOf(mActor);
    const u8 bit9 = static_cast<u8>((detail::readField<u32>(player, 0x854) >> 9) & 1u);
    detail::writeField<u8>(player, 0x12a8, bit9);
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12aa, static_cast<u8>(0u));

    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        botw::abi::call<void>(0x0344a830u, body,
                              detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
    }

    auto* player_view = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player_view->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 1u);

    botw::abi::call<void>(0x030734d8u, 0xdu);

    player = detail::ptrOf(mActor);
    if ((detail::readField<u32>(player, 0x83c) & 0x8u) != 0u) {
        const auto* rune_name = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 1u);
        const auto* selected = detail::fieldPtr<const sead::SafeString>(player, 0x91c);
        if (!safeStringsEqual(selected, rune_name)) {
            botw::abi::call<void>(0x02d98f68u, detail::ptrOf(mActor));
        }
    }
}

void PlayerSquatWait::leave_() {
    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        auto* player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344a830u, body, static_cast<u32>(player->mField1700));
    }

    auto* player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 0u);

    botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), detail::readGlobal<f32>(0x101d9040u));

    player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d90c0u)));
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    if (safeStringsEqual(cur, target.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
}

bool PlayerSquatWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490038u, 0x104910d4u, 0x101d9008u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8fe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8fd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8fc8u>>(type);
}

void PlayerSquatWait::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mAtnTurnDiffAng_s, "AtnTurnDiffAng");
}

bool PlayerSquatWait::isChangeable() const { return static_cast<u8>(mChangeableFlag) != 0; }

BOTW_EXPORT(0x02cd9420, &PlayerSquatWait::enter_);
BOTW_EXPORT(0x02cda5f4, &PlayerSquatWait::leave_);
BOTW_EXPORT(0x02cdac34, &PlayerSquatWait::isChangeable);
BOTW_EXPORT(0x02cda768, &PlayerSquatWait::loadParams_);
BOTW_EXPORT(0x02cdaaa0, &PlayerSquatWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdabe0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd93b0, &constructAction<PlayerSquatWait, 0x101d90fcu, 0x02c6430cu, PlayerAction>);

} // namespace uking::action
