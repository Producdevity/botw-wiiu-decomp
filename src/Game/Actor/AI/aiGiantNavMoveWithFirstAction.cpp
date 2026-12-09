#include "Game/Actor/AI/aiGiantNavMoveWithFirstAction.h"

namespace uking::ai {

bool GiantNavMoveWithFirstAction::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02654800u, this, heap);
}

void GiantNavMoveWithFirstAction::leave_() { botw::abi::call<void>(0x02655eacu, this); }

bool GiantNavMoveWithFirstAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c208u, 0x1048c20cu, 0x101011fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c204u, 0x1048c200u, 0x101011ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101011dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101011ccu>>(type);
}

void GiantNavMoveWithFirstAction::loadParams_() { botw::abi::call<void>(0x02655eb0u, this); }

BOTW_EXPORT(0x02656884, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026547acu>);
BOTW_EXPORT(0x026568d8, &GiantNavMoveWithFirstAction::init_);
BOTW_EXPORT(0x02656ab0, &GiantNavMoveWithFirstAction::leave_);
BOTW_EXPORT(0x02656c64, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02656ca0, &aiPostLeave);
BOTW_EXPORT(0x02656cac, &GiantNavMoveWithFirstAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02656ab4, &GiantNavMoveWithFirstAction::loadParams_);

} // namespace uking::ai
