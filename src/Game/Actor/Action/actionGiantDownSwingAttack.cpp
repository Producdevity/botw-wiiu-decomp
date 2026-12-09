// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantDownSwingAttack.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GiantDownSwingAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489100u, 0x10489104u, 0x100644a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048778cu, 0x10487790u, 0x10064498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487784u, 0x10487788u, 0x10064488u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10064478u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10064468u>>(type);
}

BOTW_EXPORT(0x0225cdfc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020f4078u>);
BOTW_EXPORT(0x0225d06c, &GiantDownSwingAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0225cd90,
            &constructActionWithPad<GiantDownSwingAttack, 0x100644d0u, 0x020f3fe4u, 0xc4u>);

} // namespace uking::action
