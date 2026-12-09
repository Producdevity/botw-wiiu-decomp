#include "Game/Actor/AI/aiGolemSleepNormal.h"

namespace uking::ai {

bool GolemSleepNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028e7fd8u, this, heap);
}

bool GolemSleepNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2d4u, 0x1048c2d8u, 0x10103c64u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c218u, 0x1048c21cu, 0x10103c04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10103bf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10103be4u>>(type);
}

BOTW_EXPORT(0x02664abc, &GolemSleepNormal::init_);
BOTW_EXPORT(0x026653ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026653e8, &aiPostLeave);
BOTW_EXPORT(0x02665548, &GolemSleepNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
