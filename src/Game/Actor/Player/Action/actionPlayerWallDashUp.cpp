// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWallDashUp.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerWallDashUp::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mMinSpeedF_s, "MinSpeedF");
    getStaticParam(&mMaxSpeedF_s, "MaxSpeedF");
}

bool PlayerWallDashUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900b8u, 0x1049115cu, 0x101dce6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dce5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dce4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dce3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dce2cu>>(type);
}

bool PlayerWallDashUp::isChangeable() const { return true; }

void PlayerWallDashUp::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x840);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x840, static_cast<u32>((val_1 & 0xfff7ffffu)));
}

BOTW_EXPORT(0x02cf667c, &PlayerWallDashUp::leave_);
BOTW_EXPORT(0x02cf6690, &PlayerWallDashUp::loadParams_);

BOTW_EXPORT(0x02cf69e8, &PlayerWallDashUp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf6b28, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cf6b7c, &PlayerWallDashUp::isChangeable);

} // namespace uking::action
