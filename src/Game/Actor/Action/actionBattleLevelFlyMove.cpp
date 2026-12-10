// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleLevelFlyMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BattleLevelFlyMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487944u, 0x10487948u, 0x10023e9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048793cu, 0x10487940u, 0x10023e8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10023e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10023e6cu>>(type);
}

void BattleLevelFlyMove::loadParams_() {
    botw::abi::call<void>(0x0210ff3cu, this);
    getStaticParam(&mASName_s, "ASName");
}

void BattleLevelFlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0210f59cu, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0xa4);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0210f1a8, &BattleLevelFlyMove::enter_);
BOTW_EXPORT(0x0210f214, &BattleLevelFlyMove::loadParams_);
BOTW_EXPORT(0x0210f154, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0210f534u>);
BOTW_EXPORT(0x0210f308, &BattleLevelFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
