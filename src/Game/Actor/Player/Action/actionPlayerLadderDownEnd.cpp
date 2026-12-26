// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderDownEnd.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/Action/actionVector.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLadderDownEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff78u, 0x10491018u, 0x101d21d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d21c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d21b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d21a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2198u>>(type);
}

bool PlayerLadderDownEnd::isFinished() const {
    return botw::abi::tail_call<bool>(0x02d82148u, detail::ptrOf(mActor));
}

void PlayerLadderDownEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_1 | 0x200000u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_2 | 0x10u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_3 | 2u)));
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_4 | 0x200u)));
    botw::abi::call<void>(0x02d69d08u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d21ecu), 1u,
                          -1.0f);
}

void PlayerLadderDownEnd::calc_() {
    constexpr u32 kAtan2 = 0x04210e90u;
    constexpr u32 kGetRootMotion = 0x0370eda4u;
    constexpr u32 kRotateY = 0x037ce568u;
    constexpr u32 kSetPosition = 0x02da1fc4u;
    constexpr s32 kFrontDir = 0x1570;
    constexpr s32 kMtxRowSize = 0x10;
    constexpr s32 kPosition = 0x12d4;
    const auto* actor = actor::actorView(mActor);
    sead::Vector3f front{detail::readField<f32>(actor, kFrontDir),
                         detail::readField<f32>(actor, kFrontDir + kMtxRowSize),
                         detail::readField<f32>(actor, kFrontDir + 2 * kMtxRowSize)};
    detail::normalize(front);
    const f32 angle =
        botw::abi::call<f32>(kAtan2, static_cast<f32>(front.x), static_cast<f32>(front.z));
    botw::GuestLocal<sead::Vector3f> motion(*botw::abi::call<const sead::Vector3f*>(
        kGetRootMotion, detail::ptrOf(actor::actorView(mActor)->mASList)));
    botw::abi::call<void>(kRotateY, motion.ptr(), angle);
    auto* player = detail::ptrOf(mActor);
    const f32 delta = actor::getDeltaTime();
    auto* position = detail::fieldPtr<sead::Vector3f>(player, kPosition);
    position->x = position->x + motion->x * delta;
    position->y = position->y + motion->y * delta;
    position->z = position->z + motion->z * delta;
    botw::abi::call<void>(kSetPosition, detail::ptrOf(mActor),
                          detail::fieldPtr(detail::ptrOf(mActor), kPosition));
}

BOTW_EXPORT(0x02ca323c, &PlayerLadderDownEnd::isFinished);
BOTW_EXPORT(0x02ca3244, &PlayerLadderDownEnd::enter_);
BOTW_EXPORT(0x02ca3790, &PlayerLadderDownEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca38d0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca31d8,
            &constructActionWithPad<PlayerLadderDownEnd, 0x101d2214u, 0x02c6430cu, 0x4u>);
BOTW_EXPORT(0x02ca32d4, &PlayerLadderDownEnd::calc_);

} // namespace uking::action
