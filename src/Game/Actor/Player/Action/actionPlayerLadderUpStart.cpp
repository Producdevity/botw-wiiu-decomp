// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderUpStart.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLadderUpStart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff94u, 0x10491034u, 0x101d2d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2d34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2d24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2d14u>>(type);
}

void PlayerLadderUpStart::loadParams_() { getStaticParam(&mJumpHeight_s, "JumpHeight"); }

void PlayerLadderUpStart::calc_() {
    constexpr u32 kSetPosition = 0x02da1fc4u;
    constexpr u32 kIsASFinished = 0x0370e3bcu;
    constexpr s32 kPosition = 0x12d4;
    constexpr s32 kVelocity = 0x12e0;
    auto* player = detail::ptrOf(mActor);
    const f32 delta = actor::getDeltaTime();
    const auto* velocity = detail::fieldPtr<const sead::Vector3f>(player, kVelocity);
    auto* position = detail::fieldPtr<sead::Vector3f>(player, kPosition);
    position->x = position->x + velocity->x * delta;
    position->y = position->y + velocity->y * delta;
    position->z = position->z + velocity->z * delta;
    botw::abi::call<void>(kSetPosition, detail::ptrOf(mActor),
                          detail::fieldPtr(detail::ptrOf(mActor), kPosition));
    if (botw::abi::call<u32>(kIsASFinished, detail::ptrOf(actor::actorView(mActor)->mASList), 0,
                             0) != 0u) {
        detail::setFinished(this);
    }
}

BOTW_EXPORT(0x02ca7ec0, &PlayerLadderUpStart::loadParams_);
BOTW_EXPORT(0x02ca81c4, &PlayerLadderUpStart::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca8304, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca7980,
            &constructActionWithPad<PlayerLadderUpStart, 0x101d2da4u, 0x02c6430cu, 0x4u>);
BOTW_EXPORT(0x02ca7db4, &PlayerLadderUpStart::calc_);

} // namespace uking::action
