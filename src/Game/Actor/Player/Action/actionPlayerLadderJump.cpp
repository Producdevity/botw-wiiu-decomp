// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderJump.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLadderJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff80u, 0x10491020u, 0x101d24ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d24dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d24ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d24bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d24acu>>(type);
}

void PlayerLadderJump::loadParams_() { getStaticParam(&mEnergyJump_s, "EnergyJump"); }

void PlayerLadderJump::leave_() {
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x12d0);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x12c8);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x12cc);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12d4, fval_2);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12d8, fval_3);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12dc, fval_1);
}

BOTW_EXPORT(0x02ca487c, &PlayerLadderJump::leave_);
BOTW_EXPORT(0x02ca489c, &PlayerLadderJump::loadParams_);
BOTW_EXPORT(0x02ca4ba0, &PlayerLadderJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca4ce0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca42d4, &constructActionWithPad<PlayerLadderJump, 0x101d2548u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
