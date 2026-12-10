// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseSlippedWalk.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BattleCloseSlippedWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048790cu, 0x10487910u, 0x100239d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487904u, 0x10487908u, 0x100239c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877b0u, 0x104877acu, 0x100239b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x100239a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10023994u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10023984u>>(type);
}

bool BattleCloseSlippedWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0210dec4u, this, heap);
}
void BattleCloseSlippedWalk::calc_() { botw::abi::tail_call<void>(0x0210deccu, this); }
void BattleCloseSlippedWalk::leave_() { botw::abi::tail_call<void>(0x0210ded0u, this); }

void BattleCloseSlippedWalk::loadParams_() {
    botw::abi::call<void>(0x0210ded4u, this);
    getStaticParam(&mASName_s, "ASName");
}

void BattleCloseSlippedWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0210dec8u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x70);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0210e294, &BattleCloseSlippedWalk::enter_);
BOTW_EXPORT(0x0210e2fc, &BattleCloseSlippedWalk::loadParams_);
BOTW_EXPORT(0x0210e290, &BattleCloseSlippedWalk::init_);
BOTW_EXPORT(0x0210e2f4, &BattleCloseSlippedWalk::calc_);
BOTW_EXPORT(0x0210e2f8, &BattleCloseSlippedWalk::leave_);
BOTW_EXPORT(0x0210e23c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0210de70u>);
BOTW_EXPORT(0x0210e3fc, &BattleCloseSlippedWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
