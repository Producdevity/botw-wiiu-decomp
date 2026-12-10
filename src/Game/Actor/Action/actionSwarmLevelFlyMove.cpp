// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmLevelFlyMove.h"

namespace uking::action {

bool SwarmLevelFlyMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa6cu, 0x1048aa70u, 0x100ac550u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x100ac540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ac530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ac520u>>(type);
}

bool SwarmLevelFlyMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e192cu, this, heap);
}
void SwarmLevelFlyMove::leave_() { botw::abi::tail_call<void>(0x022e2a1cu, this); }

BOTW_EXPORT(0x0240cb28, &SwarmLevelFlyMove::init_);
BOTW_EXPORT(0x0240d250, &SwarmLevelFlyMove::leave_);
BOTW_EXPORT(0x0240cad4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e176cu>);
BOTW_EXPORT(0x0240d678, &SwarmLevelFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
