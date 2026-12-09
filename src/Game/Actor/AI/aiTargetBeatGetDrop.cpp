#include "Game/Actor/AI/aiTargetBeatGetDrop.h"

namespace uking::ai {

bool TargetBeatGetDrop::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0291c614u, this, heap);
}

void TargetBeatGetDrop::leave_() { botw::abi::call<void>(0x0291cbdcu, this); }

bool TargetBeatGetDrop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de5cu, 0x1048de60u, 0x101653e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048de54u, 0x1048de58u, 0x101653c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101653b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101653a8u>>(type);
}

BOTW_EXPORT(0x0291d164, &TargetBeatGetDrop::init_);
BOTW_EXPORT(0x0291d7e8, &TargetBeatGetDrop::leave_);
BOTW_EXPORT(0x0291dbc0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0291dbfc, &aiPostLeave);
BOTW_EXPORT(0x0291dc08, &TargetBeatGetDrop::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
