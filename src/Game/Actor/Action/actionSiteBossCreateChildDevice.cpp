// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossCreateChildDevice.h"

namespace uking::action {

void SiteBossCreateChildDevice::loadParams_() {
    getDynamicParam(&mIsCreateA_d, "IsCreateA");
    getDynamicParam(&mIsCreateB_d, "IsCreateB");
    getDynamicParam(&mIsCreateC_d, "IsCreateC");
    getDynamicParam(&mIsCreateD_d, "IsCreateD");
}

bool SiteBossCreateChildDevice::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6dcu, 0x1048a6e0u, 0x100a0c0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0becu>>(type);
}

BOTW_EXPORT(0x023c02b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023c0f3c, &SiteBossCreateChildDevice::loadParams_);
BOTW_EXPORT(0x023c1864, &SiteBossCreateChildDevice::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
