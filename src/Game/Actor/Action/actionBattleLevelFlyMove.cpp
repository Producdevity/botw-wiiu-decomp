// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleLevelFlyMove.h"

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

BOTW_EXPORT(0x0210f214, &BattleLevelFlyMove::loadParams_);
BOTW_EXPORT(0x0210f154, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0210f534u>);
BOTW_EXPORT(0x0210f308, &BattleLevelFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
