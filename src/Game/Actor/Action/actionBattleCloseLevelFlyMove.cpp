// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseLevelFlyMove.h"

#include "Game/Actor/Action/actionCommon.h"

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

void BattleCloseLevelFlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0210a214u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0xa8);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02109e54, &BattleCloseLevelFlyMove::enter_);
BOTW_EXPORT(0x02109ebc, &BattleCloseLevelFlyMove::loadParams_);
BOTW_EXPORT(0x02109e50, &BattleCloseLevelFlyMove::init_);
BOTW_EXPORT(0x02109eb4, &BattleCloseLevelFlyMove::calc_);
BOTW_EXPORT(0x02109eb8, &BattleCloseLevelFlyMove::leave_);
BOTW_EXPORT(0x02109dfc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0210a1a0u>);
BOTW_EXPORT(0x02109fb0, &BattleCloseLevelFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
