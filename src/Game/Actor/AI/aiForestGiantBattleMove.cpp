// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantBattleMove.h"

namespace uking::ai {

bool ForestGiantBattleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bff4u, 0x1048bff8u, 0x100f8880u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ba2cu, 0x1048ba28u, 0x100f8870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f8860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f8850u>>(type);
}

bool ForestGiantBattleMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x029662dcu, this, heap);
}

void ForestGiantBattleMove::leave_() { botw::abi::tail_call<void>(0x02966938u, this); }

void ForestGiantBattleMove::loadParams_() {
    botw::abi::call<void>(0x0296693cu, this); // uking::ai::WaitNearTarget::loadParams_
    getStaticParam(&mAttackHeightMin_s, "AttackHeightMin");
    getStaticParam(&mAttackHeightMax_s, "AttackHeightMax");
}

BOTW_EXPORT(0x0261dfa0, &ForestGiantBattleMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0261dbf4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02966288u>);
BOTW_EXPORT(0x0261dc48, &ForestGiantBattleMove::init_);
BOTW_EXPORT(0x0261de4c, &ForestGiantBattleMove::leave_);
BOTW_EXPORT(0x0261de50, &ForestGiantBattleMove::loadParams_);

} // namespace uking::ai
