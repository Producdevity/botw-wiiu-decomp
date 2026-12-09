#include "Game/Actor/AI/aiDgnObj_DLC_DungeonRotateTag.h"

namespace uking::ai {

bool DgnObj_DLC_DungeonRotateTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b9e0u, 0x1048b9e4u, 0x100e02c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e02b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e02a8u>>(type);
}

BOTW_EXPORT(0x02561a28, (&constructAiZero<DgnObj_DLC_DungeonRotateTag, kAiCtor, 0x100e0328u>));
BOTW_EXPORT(0x02561a9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02561e74, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02561eb0, &aiPostLeave);
BOTW_EXPORT(0x02561ebc, &DgnObj_DLC_DungeonRotateTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
