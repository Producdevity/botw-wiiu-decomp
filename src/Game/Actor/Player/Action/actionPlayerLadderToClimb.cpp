// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderToClimb.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct PlayerLadderToClimbActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mCtrl394{};
    BOTW_PAD(0x398, 0x544);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0xdbc);
    be<u32> mAngle16a0{};
};
BOTW_CHECK_OFFSET(PlayerLadderToClimbActorView, mCtrl394, 0x394);
BOTW_CHECK_OFFSET(PlayerLadderToClimbActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerLadderToClimbActorView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(PlayerLadderToClimbActorView, mAngle16a0, 0x16a0);

} // namespace

void PlayerLadderToClimb::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = reinterpret_cast<PlayerLadderToClimbActorView*>(detail::ptrOf(mActor));
    p->mFlags8e0 = static_cast<u32>(p->mFlags8e0) | 0x00200000u;
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x00000010u;
    botw::abi::call<void>(0x02d69d08u, p);
    botw::GuestLocal<be<u32>> curAngle;
    botw::abi::call<void>(0x02d5a5d8u, p, curAngle.ptr());
    const u32 mask = *reinterpret_cast<const be<u32>*>(detail::globalPtr(0x1031c9f4u));
    botw::GuestLocal<be<u32>> diffAngle;
    botw::GuestLocal<be<u32>> threshAngle;
    *diffAngle = (static_cast<u32>(p->mAngle16a0) - static_cast<u32>(*curAngle)) & mask;
    *threshAngle = mask & 0x20000000u;
    const u32 side = botw::abi::call<u32>(0x02d69d4cu, p, diffAngle.ptr(), threshAngle.ptr());
    const f32 spd = (side == 2u) ? -1.0f : 1.0f;
    botw::abi::call<void>(0x03713060u, detail::ptrOf(p->mCtrl394), 1u, 0u, spd);
    botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101d2a58u), 1u, -1.0f);
}

bool PlayerLadderToClimb::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff8cu, 0x1049102cu, 0x101d2a40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2a30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2a10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2a00u>>(type);
}

bool PlayerLadderToClimb::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ca6adc, &PlayerLadderToClimb::enter_);
BOTW_EXPORT(0x02ca725c, &PlayerLadderToClimb::isChangeable);
BOTW_EXPORT(0x02ca70c8, &PlayerLadderToClimb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca7208, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca6a78,
            &constructActionWithPad<PlayerLadderToClimb, 0x101d2a80u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
