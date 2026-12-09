// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownloadShiekSensorMoveIcon.h"

namespace uking::action {

bool DownloadShiekSensorMoveIcon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f74u, 0x10487f78u, 0x10033608u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100335f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100335e8u>>(type);
}

BOTW_EXPORT(0x02166054, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021663e0, &DownloadShiekSensorMoveIcon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
