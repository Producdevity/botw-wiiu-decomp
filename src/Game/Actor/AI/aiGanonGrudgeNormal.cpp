#include "Game/Actor/AI/aiGanonGrudgeNormal.h"

namespace uking::ai {

void GanonGrudgeNormal::leave_() { botw::abi::call<void>(0x025c6c00u, this); }

bool GanonGrudgeNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c148u, 0x1048c14cu, 0x100fdff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x100fdfe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fdfd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fdfc0u>>(type);
}

void GanonGrudgeNormal::loadParams_() { botw::abi::call<void>(0x025c6c6cu, this); }

BOTW_EXPORT(0x02642048, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x026421ac, &GanonGrudgeNormal::leave_);
BOTW_EXPORT(0x026422a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026422dc, &aiPostLeave);
BOTW_EXPORT(0x0264230c, &GanonGrudgeNormal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026421b0, &GanonGrudgeNormal::loadParams_);

} // namespace uking::ai
