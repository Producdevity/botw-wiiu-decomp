#include "Game/Actor/AI/aiCreateCarryActor.h"

namespace uking::ai {

bool CreateCarryActor::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02557c18u, this, heap);
}

void CreateCarryActor::leave_() { botw::abi::call<void>(0x02558050u, this); }

bool CreateCarryActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b900u, 0x1048b904u, 0x100de4d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b8f0u, 0x1048b8f4u, 0x100de4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100de4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100de4a0u>>(type);
}

BOTW_EXPORT(0x02559e40, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02557bbcu>);
BOTW_EXPORT(0x02559e94, &CreateCarryActor::init_);
BOTW_EXPORT(0x02559ea0, &CreateCarryActor::leave_);
BOTW_EXPORT(0x02559f44, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02559f80, &aiPostLeave);
BOTW_EXPORT(0x02559f8c, &CreateCarryActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
