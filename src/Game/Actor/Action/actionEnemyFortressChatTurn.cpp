// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyFortressChatTurn.h"

namespace uking::action {

bool EnemyFortressChatTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488190u, 0x10488194u, 0x1003950cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488180u, 0x10488184u, 0x100394fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100394d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100394c4u>>(type);
}

void EnemyFortressChatTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0218526cu, this, params);
}
void EnemyFortressChatTurn::leave_() { botw::abi::tail_call<void>(0x02185478u, this); }

void EnemyFortressChatTurn::loadParams_() {
    botw::abi::call<void>(0x0218547cu, this);
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x02187a5c, &EnemyFortressChatTurn::loadParams_);
BOTW_EXPORT(0x021879c4, &EnemyFortressChatTurn::enter_);
BOTW_EXPORT(0x02187a58, &EnemyFortressChatTurn::leave_);
BOTW_EXPORT(0x02187ec0, &EnemyFortressChatTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
