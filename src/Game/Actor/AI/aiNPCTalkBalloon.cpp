#include "Game/Actor/AI/aiNPCTalkBalloon.h"

namespace uking::ai {

bool NPCTalkBalloon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ced4u, 0x1048ced0u, 0x101322b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101322a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10132290u>>(type);
}

BOTW_EXPORT(0x027c96a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027cad40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027cad7c, &aiPostLeave);
BOTW_EXPORT(0x027cad88, &NPCTalkBalloon::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
