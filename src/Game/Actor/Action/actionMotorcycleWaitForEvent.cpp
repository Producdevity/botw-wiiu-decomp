// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleWaitForEvent.h"

namespace uking::action {

bool MotorcycleWaitForEvent::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487094u, 0x10487098u, 0x1000fe68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000fe58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000fe48u>>(type);
}

BOTW_EXPORT(0x020867c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02086a6c, &MotorcycleWaitForEvent::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
