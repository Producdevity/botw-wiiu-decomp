#include "Game/Actor/AI/aiWizzrobeWeatherMagic.h"

namespace uking::ai {

bool WizzrobeWeatherMagic::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e320u, 0x1048e324u, 0x10174a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10174a50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10174a40u>>(type);
}

BOTW_EXPORT(0x02988e74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0298a844, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0298a880, &aiPostLeave);
BOTW_EXPORT(0x0298a88c, &WizzrobeWeatherMagic::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
