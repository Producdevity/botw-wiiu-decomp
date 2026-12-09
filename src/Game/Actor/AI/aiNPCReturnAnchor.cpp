#include "Game/Actor/AI/aiNPCReturnAnchor.h"

namespace uking::ai {

bool NPCReturnAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce90u, 0x1048ce94u, 0x101304e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101304d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101304c4u>>(type);
}

BOTW_EXPORT(0x027b4df4, (&constructAiZero<NPCReturnAnchor, kAiCtor, 0x101305c4u>));
BOTW_EXPORT(0x027b4e58, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027b596c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027b59a8, &aiPostLeave);
BOTW_EXPORT(0x027b59b4, &NPCReturnAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
