// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMagnetSubject.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct MagnetSubjectPlayerView {
    BOTW_PAD(0x00, 0x8dc);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x12a8 - 0x8e8);
    be<u8> mState12a8{};
    be<u8> mState12a9{};
    be<u8> mState12aa{};
    BOTW_PAD(0x12ab, 0x0d);
    be<f32> mParam12b8{};
    be<f32> mParam12bc{};
    be<f32> mParam12c0{};
    be<f32> mParam12c4{};
    BOTW_PAD(0x12c8, 0x1b1c - 0x12c8);
    be<f32> mMagnetVal{};
};
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mState12a8, 0x12a8);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mParam12b8, 0x12b8);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mMagnetVal, 0x1b1c);

} // namespace

void PlayerMagnetSubject::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 1u | 0x08000000u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 4u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x00400000u | 0x20u;
    botw::abi::call<void>(0x02cb0070u, this);
    botw::abi::call<void>(0x02d4b14cu, player, detail::globalPtr(0x101d41ecu), 0u, -1.0f);
    f32 val = 0.0f;
    if (void* mgr = detail::readGlobalPtr(0x10467be0u)) {
        val = botw::abi::call<f32>(0x02e2a238u, mgr, 0.0f);
    }
    player->mMagnetVal = val;
    player->mState12a8 = 0;
    player->mState12a9 = 0;
    player->mState12aa = 0;
    player->mParam12b8 = 0.0f;
    player->mParam12bc = 0.0f;
    player->mParam12c0 = 0.0f;
    player->mParam12c4 = 0.0f;
}

void PlayerMagnetSubject::loadParams_() { getStaticParam(&mDRCEnergy_s, "DRCEnergy"); }

bool PlayerMagnetSubject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffb0u, 0x10491050u, 0x101d41b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d41a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d4198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d4188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4178u>>(type);
}

bool PlayerMagnetSubject::isChangeable() const { return false; }

bool PlayerMagnetSubject::isFailed() const {
    constexpr u32 kMagneCatchMgr = 0x10467be0u;
    constexpr u32 kIsReleased = 0x02e2a01cu;
    auto* mgr = detail::readGlobalPtr(kMagneCatchMgr);
    return mgr != nullptr && botw::abi::call<u32>(kIsReleased, mgr) != 0u;
}

BOTW_EXPORT(0x02cb07cc, &PlayerMagnetSubject::enter_);
BOTW_EXPORT(0x02cb1334, &PlayerMagnetSubject::loadParams_);

BOTW_EXPORT(0x02cb162c, &PlayerMagnetSubject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb176c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cb17c0, &PlayerMagnetSubject::isChangeable);

BOTW_EXPORT(0x02caffb4,
            &constructActionWithPad<PlayerMagnetSubject, 0x101d4264u, 0x02c6430cu, 0x4u>);
BOTW_EXPORT(0x02cb0020, &PlayerMagnetSubject::isFailed);

} // namespace uking::action
