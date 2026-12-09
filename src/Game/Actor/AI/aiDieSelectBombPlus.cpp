#include "Game/Actor/AI/aiDieSelectBombPlus.h"

namespace uking::ai {

bool DieSelectBombPlus::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02563494u, this, heap);
}

void DieSelectBombPlus::leave_() { botw::abi::call<void>(0x02563630u, this); }

bool DieSelectBombPlus::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba08u, 0x1048ba0cu, 0x100e09ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b804u, 0x1048b808u, 0x100e09dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e09ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e09bcu>>(type);
}

void DieSelectBombPlus::loadParams_() { botw::abi::call<void>(0x02563634u, this); }

BOTW_EXPORT(0x02563ac8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02563440u>);
BOTW_EXPORT(0x02563b1c, &DieSelectBombPlus::init_);
BOTW_EXPORT(0x02563b28, &DieSelectBombPlus::leave_);
BOTW_EXPORT(0x02563bd8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02563c14, &aiPostLeave);
BOTW_EXPORT(0x02563c2c, &DieSelectBombPlus::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02563a64, (&constructAiZero<DieSelectBombPlus, 0x025633dcu, 0x100e0a0cu, 0x0u>));
BOTW_EXPORT(0x02563b2c, &DieSelectBombPlus::loadParams_);

} // namespace uking::ai
