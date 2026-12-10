// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyFortressSimpleAction.h"

namespace uking::action {

void EnemyFortressSimpleAction::loadParams_() {
    botw::abi::call<void>(0x02225540u, this); // base::loadParams_
    getStaticParam(&mNoRequestTime_s, "NoRequestTime");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

bool EnemyFortressSimpleAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881a8u, 0x104881acu, 0x100396d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881a0u, 0x104881a4u, 0x10039698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488198u, 0x1048819cu, 0x10039688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10039678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10039668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10039658u>>(type);
}

bool EnemyFortressSimpleAction::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02225984u, this, heap);
}

BOTW_EXPORT(0x021881a0, &EnemyFortressSimpleAction::init_);
BOTW_EXPORT(0x02188458, &EnemyFortressSimpleAction::loadParams_);

BOTW_EXPORT(0x02188698, &EnemyFortressSimpleAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
