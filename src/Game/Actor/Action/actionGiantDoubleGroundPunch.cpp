// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantDoubleGroundPunch.h"

namespace uking::action {

bool GiantDoubleGroundPunch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890fcu, 0x104890f8u, 0x100641f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488d84u, 0x10488d88u, 0x100641e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x100641d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100641c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100641b8u>>(type);
}

BOTW_EXPORT(0x0225cbc0, &GiantDoubleGroundPunch::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
