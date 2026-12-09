// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHoverPredictVacuumShoot.h"

namespace uking::action {

bool HoverPredictVacuumShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895e8u, 0x104895ecu, 0x100704dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104895e0u, 0x104895e4u, 0x100704ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100704bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100704acu>>(type);
}

bool HoverPredictVacuumShoot::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02361c70u, this, heap);
}
void HoverPredictVacuumShoot::calc_() { botw::abi::tail_call<void>(0x02361d84u, this); }
void HoverPredictVacuumShoot::loadParams_() { botw::abi::tail_call<void>(0x02362030u, this); }

BOTW_EXPORT(0x022a0a1c, &HoverPredictVacuumShoot::init_);
BOTW_EXPORT(0x022a0a90, &HoverPredictVacuumShoot::calc_);
BOTW_EXPORT(0x022a0ad8, &HoverPredictVacuumShoot::loadParams_);
BOTW_EXPORT(0x022a0be8, &HoverPredictVacuumShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
