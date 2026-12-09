#include "Game/Actor/AI/aiForkBeastGanonRoot.h"

namespace uking::ai {

bool ForkBeastGanonRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0315a39cu, this, heap);
}

void ForkBeastGanonRoot::leave_() { botw::abi::call<void>(0x0315a5e0u, this); }

bool ForkBeastGanonRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c064u, 0x1048c068u, 0x100fa648u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1e4u, 0x1048b1e8u, 0x100fa638u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fa628u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fa618u>>(type);
}

BOTW_EXPORT(0x02628aa0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0315a098u>);
BOTW_EXPORT(0x02628af4, &ForkBeastGanonRoot::init_);
BOTW_EXPORT(0x02628b00, &ForkBeastGanonRoot::leave_);
BOTW_EXPORT(0x02628b6c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02628ba8, &aiPostLeave);
BOTW_EXPORT(0x02628bb4, &ForkBeastGanonRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
