#include "Game/Actor/AI/aiIbutsuWaterFallRoot.h"

namespace uking::ai {

bool IbutsuWaterFallRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026cb144u, this, heap);
}

void IbutsuWaterFallRoot::leave_() { botw::abi::call<void>(0x026cb70cu, this); }

bool IbutsuWaterFallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c694u, 0x1048c698u, 0x10112924u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10112914u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10112904u>>(type);
}

BOTW_EXPORT(0x026cb274, &IbutsuWaterFallRoot::init_);
BOTW_EXPORT(0x026cbae8, &IbutsuWaterFallRoot::leave_);
BOTW_EXPORT(0x026cbb9c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026cbbd8, &aiPostLeave);
BOTW_EXPORT(0x026cbbe4, &IbutsuWaterFallRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
