// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveByAnimeDrivenDynAS.h"

namespace uking::action {

bool MoveByAnimeDrivenDynAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489af4u, 0x10489af8u, 0x1007d280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487558u, 0x1048755cu, 0x1007d270u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007d260u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007d250u>>(type);
}

BOTW_EXPORT(0x022fb504, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022fa430u>);
BOTW_EXPORT(0x022fb96c, &MoveByAnimeDrivenDynAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
