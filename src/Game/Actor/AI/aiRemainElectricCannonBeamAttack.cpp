#include "Game/Actor/AI/aiRemainElectricCannonBeamAttack.h"

namespace uking::ai {

bool RemainElectricCannonBeamAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d704u, 0x1048d700u, 0x1014776cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101476f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101476e4u>>(type);
}

BOTW_EXPORT(0x0285aaa4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0285aae0, &aiPostLeave);
BOTW_EXPORT(0x0285aaec, &RemainElectricCannonBeamAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
