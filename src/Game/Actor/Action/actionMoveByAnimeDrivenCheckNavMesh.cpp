// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveByAnimeDrivenCheckNavMesh.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool MoveByAnimeDrivenCheckNavMesh::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489af0u, 0x10489aecu, 0x1007d114u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487558u, 0x1048755cu, 0x1007d104u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007d0f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007d0e4u>>(type);
}

BOTW_EXPORT(0x022fafc4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022fa430u>);
BOTW_EXPORT(0x022fb374, &MoveByAnimeDrivenCheckNavMesh::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x022faf60,
    &constructActionWithPad<MoveByAnimeDrivenCheckNavMesh, 0x1007d140u, 0x022fa35cu, 0x1cu>);

} // namespace uking::action
