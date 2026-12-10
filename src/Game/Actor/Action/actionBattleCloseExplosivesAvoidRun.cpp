// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseExplosivesAvoidRun.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void BattleCloseExplosivesAvoidRun::loadParams_() {
    botw::abi::call<void>(0x020f464cu, this); // base::loadParams_
    getStaticParam(&mDamageIgnoreDist_s, "DamageIgnoreDist");
}

bool BattleCloseExplosivesAvoidRun::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104878b0u, 0x104878acu, 0x100225e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878a8u, 0x104878a4u, 0x100225a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a8u, 0x104877a4u, 0x10022598u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x10022588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10022578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10022568u>>(type);
}

void BattleCloseExplosivesAvoidRun::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0210da9cu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10022624u), 1u, 0u, 0u, -1.0f);
}

void BattleCloseExplosivesAvoidRun::leave_() {
    botw::abi::call<void>(0x0210daa4u, this);
    botw::abi::call<void>(0x02108208u, this);
}

BOTW_EXPORT(0x021081b8, &BattleCloseExplosivesAvoidRun::enter_);
BOTW_EXPORT(0x0210826c, &BattleCloseExplosivesAvoidRun::leave_);
BOTW_EXPORT(0x021082a0, &BattleCloseExplosivesAvoidRun::loadParams_);

BOTW_EXPORT(0x021091f8, &BattleCloseExplosivesAvoidRun::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021093dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02108130u>);

} // namespace uking::action
