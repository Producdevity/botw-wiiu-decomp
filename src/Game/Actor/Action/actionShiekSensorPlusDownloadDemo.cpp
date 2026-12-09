// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShiekSensorPlusDownloadDemo.h"

namespace uking::action {

void ShiekSensorPlusDownloadDemo::loadParams_() {
    getDynamicParam(&mIsPlayerClose_d, "IsPlayerClose");
}

bool ShiekSensorPlusDownloadDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5c4u, 0x1048a5c8u, 0x1009d2f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009d2e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009d2d0u>>(type);
}

BOTW_EXPORT(0x023acbf8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023accd4, &ShiekSensorPlusDownloadDemo::loadParams_);
BOTW_EXPORT(0x023ad2c4, &ShiekSensorPlusDownloadDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
