// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSuperJumpCharge.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSuperJumpCharge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490060u, 0x104910fcu, 0x101da138u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101da128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101da108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101da0f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101da0e8u>>(type);
}

void PlayerSuperJumpCharge::loadParams_() { getStaticParam(&mChargeTime_s, "ChargeTime"); }

BOTW_EXPORT(0x02ce1180, &PlayerSuperJumpCharge::loadParams_);
BOTW_EXPORT(0x02ce1484, &PlayerSuperJumpCharge::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce15c4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce0afc,
            &constructActionWithPad<PlayerSuperJumpCharge, 0x101da1a0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
