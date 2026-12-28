// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSideStepLand.h"

#include <array>
#include <bit>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SideStepLandTagPair {
    be<u32> mFirst{};
    be<u32> mSecond{};
};
BOTW_CHECK_SIZE(SideStepLandTagPair, 0x08);

struct SideStepLandPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mAsCtrl{};
    BOTW_PAD(0x398, 0x83c - 0x398);
    be<u32> mFlags83c{};
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x04);
    be<u32> mFlags848{};
    BOTW_PAD(0x84c, 0x08);
    be<u32> mFlags854{};
    BOTW_PAD(0x858, 0x894 - 0x858);
    be<u32> mFlags894{};
    BOTW_PAD(0x898, 0x8dc - 0x898);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x900 - 0x8e8);
    be<u8> mFlag900{};
    be<u8> mFlag901{};
    BOTW_PAD(0x902, 0x90c - 0x902);
    be<u8> mFlag90c{};
    BOTW_PAD(0x90d, 0xdcc - 0x90d);
    u8 mSubDcc[0x04]{};
    BOTW_PAD(0xdd0, 0x1238 - 0xdd0);
    be<f32> mPosX{};
    be<f32> mPosY{};
    be<f32> mPosZ{};
    BOTW_PAD(0x1244, 0x1298 - 0x1244);
    gptr<void> mEquipMgr{};
    BOTW_PAD(0x129c, 0x12a8 - 0x129c);
    be<u8> mFlag12a8{};
    be<u8> mFlag12a9{};
    BOTW_PAD(0x12aa, 0x12ec - 0x12aa);
    be<u32> mAngleOffset{};
    BOTW_PAD(0x12f0, 0x1694 - 0x12f0);
    be<u32> mMoveDir{};
    BOTW_PAD(0x1698, 0x16dc - 0x1698);
    be<s32> mField16dc{};
    BOTW_PAD(0x16e0, 0x179c - 0x16e0);
    be<f32> mTimer179c{};
    be<f32> mTimer17a0{};
    be<f32> mTimer17a4{};
    BOTW_PAD(0x17a8, 0x1ae4 - 0x17a8);
    be<f32> mSpeed1ae4{};
    be<f32> mSpeed1ae8{};
    BOTW_PAD(0x1aec, 0x1b44 - 0x1aec);
    be<f32> mField1b44{};
};
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mAsCtrl, 0x394);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mFlags848, 0x848);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mFlags854, 0x854);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mFlags894, 0x894);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mFlag900, 0x900);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mFlag901, 0x901);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mFlag90c, 0x90c);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mSubDcc, 0xdcc);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mPosX, 0x1238);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mEquipMgr, 0x1298);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mFlag12a8, 0x12a8);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mAngleOffset, 0x12ec);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mMoveDir, 0x1694);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mField16dc, 0x16dc);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mTimer179c, 0x179c);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mSpeed1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(SideStepLandPlayerView, mField1b44, 0x1b44);

void updateSideStepLandMoveDir(ksys::act::Actor* actor, f32 target_x, f32 target_z) {
    auto* player = reinterpret_cast<SideStepLandPlayerView*>(actor);
    const f32 dx = target_x - static_cast<f32>(player->mPosX);
    const f32 dz = target_z - static_cast<f32>(player->mPosZ);
    const f32 angle = botw::abi::call<f32>(0x04210e90u, dx, dz);
    const f32 scaled = angle * detail::readGlobal<f32>(0x101d7dacu);
    const u32 ang_bits = static_cast<u32>(botw::abi::call<u64>(0x0421184cu, scaled));

    botw::GuestLocal<be<u32>> out_ang_a(ang_bits);
    botw::GuestLocal<be<u32>> out_ang_b{};
    botw::abi::call<void>(0x02d66930u, player, out_ang_a.ptr());
    botw::abi::call<void>(0x02d5a5d8u, player, out_ang_b.ptr());

    player = reinterpret_cast<SideStepLandPlayerView*>(actor);
    const u32 sum = static_cast<u32>(*out_ang_b) + static_cast<u32>(player->mAngleOffset);
    player->mMoveDir = sum & detail::readGlobal<u32>(0x1031c9f4u);
}

} // namespace

void PlayerSideStepLand::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x18000001u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x4u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x01000000u;

    if ((static_cast<u32>(player->mFlags83c) & 0x00000100u) != 0u) {
        player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x02000000u;
        player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x10000000u;
    }

    if ((static_cast<u32>(player->mFlags894) & 0x00020000u) != 0u)
        player->mFlags848 = static_cast<u32>(player->mFlags848) | 0x4u;

    const bool use_alt = (static_cast<u32>(player->mFlags840) & 0x00000100u) != 0u &&
                         static_cast<u8>(player->mFlag901) == 0;
    const void* as_name = use_alt ? detail::globalPtr(0x101d7d90u) : detail::globalPtr(0x101d7da0u);
    const f32 blend = detail::readGlobal<f32>(0x101d7d84u);
    botw::abi::call<void>(0x02d4ad40u, player, as_name, 1u, blend);

    player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
    const u8 mode = static_cast<u8>(player->mFlag90c);
    player->mFlag12a9 = (mode == 0u || mode == 1u) ? 0u : 1u;

    const f32 zero_f = detail::readGlobal<f32>(0x101d7d88u);
    player->mFlags854 = static_cast<u32>(player->mFlags854) | 0x1u;
    player->mSpeed1ae4 = zero_f;
    player->mSpeed1ae8 = zero_f;

    botw::GuestLocal<be<u32>> dir{};
    botw::abi::call<void>(0x02d5a5d8u, player, dir.ptr());
    player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
    player->mMoveDir = static_cast<u32>(*dir);
    player->mFlag12a8 = 0;
    player->mField1b44 = zero_f;

    if ((static_cast<u32>(player->mFlags83c) & 0x00000200u) != 0u) {
        const f32 t = detail::readGlobal<f32>(0x101d7d8cu);
        player->mTimer17a4 = blend;
        player->mTimer17a0 = t;
        player->mTimer179c = t;
    }
}

void PlayerSideStepLand::calc_() {
    auto* player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
    if ((static_cast<u32>(player->mFlags83c) & 0x200u) != 0u) {
        player->mField16dc = 78;
        void* lock_mgr = detail::readGlobalPtr(0x1046ce48u);
        player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0317295cu, lock_mgr, player->mSubDcc);
        player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
    }

    if (static_cast<u8>(player->mFlag900) != 0u && static_cast<u8>(player->mFlag12a9) != 0u) {
        f32 target_x = detail::readGlobal<f32>(0x10549dd0u);
        f32 target_z = detail::readGlobal<f32>(0x10549dd8u);
        void* lock_mgr = detail::readGlobalPtr(0x1046ce48u);
        if (botw::abi::call<u32>(0x031726fcu, lock_mgr, 1u) != 0u) {
            updateSideStepLandMoveDir(detail::ptrOf(mActor), target_x, target_z);
        } else {
            botw::GuestLocal<std::array<u8, 0x10>> target_ref{};
            detail::writeField<u8>(target_ref.ptr(), 0x00, 0u);
            detail::writeField<u32>(target_ref.ptr(), 0x04, 0u);
            detail::writeField<u8>(target_ref.ptr(), 0x08, 0u);
            if (botw::abi::call<u32>(0x031727e4u, detail::readGlobalPtr(0x1046ce48u), 1u, 0u,
                                     target_ref.ptr()) != 0u) {
                void* target_mtx = botw::abi::call<void*>(0x030e3a9cu, target_ref.ptr());
                target_x = detail::readField<f32>(target_mtx, 0x0c);
                target_z = detail::readField<f32>(target_mtx, 0x2c);
            }
            botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
            updateSideStepLandMoveDir(detail::ptrOf(mActor), target_x, target_z);
        }
        player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
    }

    if ((static_cast<u32>(player->mFlags83c) & 0x100u) == 0u) {
        botw::abi::call<void>(0x02da383cu, player);
        botw::abi::call<void>(0x02d97270u, detail::ptrOf(mActor), 0u);
        player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
    }

    if ((static_cast<u32>(player->mFlags840) & 0x100u) != 0u &&
        static_cast<u8>(player->mFlag901) == 0u) {
        botw::abi::call<void>(0x02d9cfecu, player);
        player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
    }

    if (detail::vcallAt<u32>(player, 0xe8, 0x59c) != 0u) {
        botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);
        if (botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor)) != 0u) {
            botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
        }
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02de42bcu, detail::ptrOf(player->mEquipMgr), 2u) != 0u) {
        reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor))->mFlag12a8 = 1u;
    }

    player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(player->mAsCtrl), 0u, 0u) != 0u) {
        setFinished();
        return;
    }

    botw::GuestLocal<SideStepLandTagPair> tag;
    tag->mFirst = detail::readGlobal<u32>(0x101d7d2cu);
    tag->mSecond = detail::readGlobal<u32>(0x101d7d30u);
    player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(player->mAsCtrl), 2u, 0u, 0u, 0u, tag.ptr(),
                             1u) != 0u) {
        player = reinterpret_cast<SideStepLandPlayerView*>(detail::ptrOf(mActor));
        if ((static_cast<u32>(player->mFlags83c) & 0x200u) != 0u ||
            (static_cast<u32>(player->mFlags83c) & 0x100u) != 0u) {
            setFailed();
            return;
        }
        mStatePad[0] = 1u;
    }

    botw::abi::call<void>(0x02d991f8u, detail::ptrOf(mActor));
}

bool PlayerSideStepLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490008u, 0x104910a8u, 0x101d7d74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d7d64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d7d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d7d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d7d34u>>(type);
}

void PlayerSideStepLand::leave_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x17a4, -1.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x179c, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x17a0, 0.0f);
}

bool PlayerSideStepLand::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cd1c58, &PlayerSideStepLand::enter_);
BOTW_EXPORT(0x02cd1ea0, &PlayerSideStepLand::calc_);
BOTW_EXPORT(0x02cd22a0, &PlayerSideStepLand::leave_);
BOTW_EXPORT(0x02cd2720, &PlayerSideStepLand::isChangeable);
BOTW_EXPORT(0x02cd258c, &PlayerSideStepLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd26cc, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd1bf4,
            &constructActionWithPad<PlayerSideStepLand, 0x101d7dc0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
