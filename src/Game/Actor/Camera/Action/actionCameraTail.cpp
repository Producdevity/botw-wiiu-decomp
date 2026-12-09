// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraTail.h"

namespace uking::action {

bool CameraTail::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcd4u, 0x10490620u, 0x101bc144u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101bc134u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101bc124u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101bc114u>>(type);
}

BOTW_EXPORT(0x02bef69c, &CameraTail::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
