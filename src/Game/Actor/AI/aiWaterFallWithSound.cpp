#include "Game/Actor/AI/aiWaterFallWithSound.h"

namespace uking::ai {

void WaterFallWithSound::leave_() { botw::abi::call<void>(0x0296b66cu, this); }

bool WaterFallWithSound::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1fcu, 0x1048e200u, 0x10170154u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10170144u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10170134u>>(type);
}

BOTW_EXPORT(0x0296b1c4, (&constructAiZero<WaterFallWithSound, kAiCtor, 0x101701a4u>));
BOTW_EXPORT(0x0296b730, &WaterFallWithSound::leave_);
BOTW_EXPORT(0x0296b7c4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296b800, &aiPostLeave);
BOTW_EXPORT(0x0296b80c, &WaterFallWithSound::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
