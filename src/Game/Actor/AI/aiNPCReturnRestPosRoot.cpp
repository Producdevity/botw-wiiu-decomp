#include "Game/Actor/AI/aiNPCReturnRestPosRoot.h"

namespace uking::ai {

bool NPCReturnRestPosRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce98u, 0x1048ce9cu, 0x101306f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101306e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101306d4u>>(type);
}

BOTW_EXPORT(0x027b5a70, (&constructAiZero<NPCReturnRestPosRoot, kAiCtor, 0x101307acu>));
BOTW_EXPORT(0x027b5adc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027b6484, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027b64c0, &aiPostLeave);
BOTW_EXPORT(0x027b64cc, &NPCReturnRestPosRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
