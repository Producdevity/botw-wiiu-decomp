// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkInWaterDropWeaponWithSpeed.h"

namespace uking::action {

bool ForkInWaterDropWeaponWithSpeed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488bd0u, 0x10488bd4u, 0x10054e18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488a34u, 0x10488a38u, 0x10054e08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10054df8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10054de8u>>(type);
}

bool ForkInWaterDropWeaponWithSpeed::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021fd330u, this, heap);
}
void ForkInWaterDropWeaponWithSpeed::leave_() { botw::abi::tail_call<void>(0x021fd34cu, this); }

void ForkInWaterDropWeaponWithSpeed::loadParams_() {
    botw::abi::call<void>(0x021fd350u, this);
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOutWaterDepth_s, "OutWaterDepth");
}

BOTW_EXPORT(0x0220f0c0, &ForkInWaterDropWeaponWithSpeed::loadParams_);
BOTW_EXPORT(0x0220efd8, &ForkInWaterDropWeaponWithSpeed::init_);
BOTW_EXPORT(0x0220f0bc, &ForkInWaterDropWeaponWithSpeed::leave_);
BOTW_EXPORT(0x0220ef84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021fd2dcu>);
BOTW_EXPORT(0x0220f21c, &ForkInWaterDropWeaponWithSpeed::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
