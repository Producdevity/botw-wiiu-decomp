// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraMagneCatch.h"

namespace uking::action {

bool CameraMagneCatch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcacu, 0x1049060cu, 0x101baae4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc90u, 0x104905f4u, 0x101baaacu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101baa9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101baa8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101baa7cu>>(type);
}

BOTW_EXPORT(0x02bd9774, &CameraMagneCatch::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
