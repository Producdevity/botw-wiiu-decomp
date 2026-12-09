// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetUpLinear.h"

namespace uking::action {

bool GetUpLinear::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048909cu, 0x10489098u, 0x10062f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048908cu, 0x10489088u, 0x10062f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10062efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10062eecu>>(type);
}

BOTW_EXPORT(0x02256558, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02254c50u>);
BOTW_EXPORT(0x02256e1c, &GetUpLinear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
