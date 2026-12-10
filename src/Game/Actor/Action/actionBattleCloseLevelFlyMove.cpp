// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseLevelFlyMove.h"

namespace uking::action {

bool BattleCloseLevelFlyMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104878dcu, 0x104878e0u, 0x10022d18u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878d4u, 0x104878d8u, 0x10022d08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10022cf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10022ce8u>>(type);
}

bool BattleCloseLevelFlyMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0210a20cu, this, heap);
}
void BattleCloseLevelFlyMove::calc_() { botw::abi::tail_call<void>(0x0210aea0u, this); }
void BattleCloseLevelFlyMove::leave_() { botw::abi::tail_call<void>(0x0210b7f8u, this); }

void BattleCloseLevelFlyMove::loadParams_() {
    botw::abi::call<void>(0x0210b858u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02109ebc, &BattleCloseLevelFlyMove::loadParams_);
BOTW_EXPORT(0x02109e50, &BattleCloseLevelFlyMove::init_);
BOTW_EXPORT(0x02109eb4, &BattleCloseLevelFlyMove::calc_);
BOTW_EXPORT(0x02109eb8, &BattleCloseLevelFlyMove::leave_);
BOTW_EXPORT(0x02109dfc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0210a1a0u>);
BOTW_EXPORT(0x02109fb0, &BattleCloseLevelFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
