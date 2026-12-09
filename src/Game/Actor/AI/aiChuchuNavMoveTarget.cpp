#include "Game/Actor/AI/aiChuchuNavMoveTarget.h"

namespace uking::ai {

bool ChuchuNavMoveTarget::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02780d50u, this, heap);
}

void ChuchuNavMoveTarget::leave_() { botw::abi::call<void>(0x02783620u, this); }

bool ChuchuNavMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b834u, 0x1048b830u, 0x100dae28u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b82cu, 0x1048b828u, 0x100dae18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dae08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dadf8u>>(type);
}

BOTW_EXPORT(0x02543adc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027808c0u>);
BOTW_EXPORT(0x02543b30, &ChuchuNavMoveTarget::init_);
BOTW_EXPORT(0x02544728, &ChuchuNavMoveTarget::leave_);
BOTW_EXPORT(0x02544958, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02544994, &aiPostLeave);
BOTW_EXPORT(0x025449a8, &ChuchuNavMoveTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
