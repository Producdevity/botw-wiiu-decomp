// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownloadShiekSensor.h"

namespace uking::action {

bool DownloadShiekSensor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f6cu, 0x10487f70u, 0x100334c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100334b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100334a4u>>(type);
}

BOTW_EXPORT(0x02165ba0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02165f2c, &DownloadShiekSensor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
