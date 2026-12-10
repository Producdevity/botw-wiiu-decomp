// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmFlyAttack.h"

namespace uking::action {

void SwarmFlyAttack::loadParams_() {
    botw::abi::call<void>(0x0240a110u, this); // base::loadParams_
    getStaticParam(&mFailTimeInClosePos_s, "FailTimeInClosePos");
    getStaticParam(&mApplyMaterialAnimNumPerFrame_s, "ApplyMaterialAnimNumPerFrame");
    getStaticParam(&mApplyMaterialAnimDist_s, "ApplyMaterialAnimDist");
}

bool SwarmFlyAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa50u, 0x1048aa54u, 0x100abd60u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa48u, 0x1048aa4cu, 0x100abd50u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879acu, 0x104879a8u, 0x100abd40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100abd30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100abd20u>>(type);
}

bool SwarmFlyAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02409a08u, this, heap);
}

BOTW_EXPORT(0x02408df8, &SwarmFlyAttack::init_);
BOTW_EXPORT(0x0240936c, &SwarmFlyAttack::loadParams_);

BOTW_EXPORT(0x02408da4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024099a0u>);
BOTW_EXPORT(0x024096d0, &SwarmFlyAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
