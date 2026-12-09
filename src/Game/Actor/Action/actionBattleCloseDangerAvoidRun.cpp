// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseDangerAvoidRun.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void BattleCloseDangerAvoidRun::loadParams_() {
    botw::abi::call<void>(0x021082a0u,
                          this); // uking::action::BattleCloseExplosivesAvoidRun::loadParams_
    getStaticParam(&mAvoidSubAngle_s, "AvoidSubAngle");
}

bool BattleCloseDangerAvoidRun::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104878b8u, 0x104878b4u, 0x100223d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878b0u, 0x104878acu, 0x100223c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878a8u, 0x104878a4u, 0x100223b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a8u, 0x104877a4u, 0x100223a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x10022394u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10022384u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10022374u>>(type);
}

BOTW_EXPORT(0x02107650, &BattleCloseDangerAvoidRun::loadParams_);

BOTW_EXPORT(0x021075fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02108130u>);
BOTW_EXPORT(0x02107e9c, &BattleCloseDangerAvoidRun::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02107590,
            &constructActionWithPad<BattleCloseDangerAvoidRun, 0x10022428u, 0x02108060u, 0x84u>);

} // namespace uking::action
