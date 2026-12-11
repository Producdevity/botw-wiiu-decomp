#include "Game/Actor/AI/aiAirOctaWait.h"

namespace uking::ai {

bool AirOctaWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b210u, 0x1048b20cu, 0x100c8a10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c8a00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c89f0u>>(type);
}

void AirOctaWait::loadParams_() {
    getDynamicParam(&mIsSameChange_d, "IsSameChange");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

BOTW_EXPORT(0x024cab20, &AirOctaWait::loadParams_);
BOTW_EXPORT(0x024ca21c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024caf04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024caf40, &aiPostLeave);
BOTW_EXPORT(0x024caf4c, &AirOctaWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
