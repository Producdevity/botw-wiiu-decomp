#include "Game/Actor/AI/aiWindGeneratorSignal.h"

namespace uking::ai {

bool WindGeneratorSignal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0297baf8u, this, heap);
}

void WindGeneratorSignal::leave_() { botw::abi::call<void>(0x0297bcfcu, this); }

bool WindGeneratorSignal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2d8u, 0x1048e2dcu, 0x10173130u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048e2d0u, 0x1048e2d4u, 0x10173120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10173110u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10173100u>>(type);
}

void WindGeneratorSignal::loadParams_() { botw::abi::call<void>(0x0297bd00u, this); }

BOTW_EXPORT(0x0297c1f4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0297c248, &WindGeneratorSignal::init_);
BOTW_EXPORT(0x0297c254, &WindGeneratorSignal::leave_);
BOTW_EXPORT(0x0297c36c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0297c3a8, &aiPostLeave);
BOTW_EXPORT(0x0297c3b4, &WindGeneratorSignal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0297c190, (&constructAiZero<WindGeneratorSignal, 0x0297ba94u, 0x10173148u, 0x0u>));
BOTW_EXPORT(0x0297c258, &WindGeneratorSignal::loadParams_);

} // namespace uking::ai
