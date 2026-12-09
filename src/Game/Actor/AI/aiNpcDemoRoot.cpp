#include "Game/Actor/AI/aiNpcDemoRoot.h"

namespace uking::ai {

bool NpcDemoRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce40u, 0x1048ce44u, 0x1012ea78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012ea68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012ea58u>>(type);
}

BOTW_EXPORT(0x0279fc04, (&constructAiZero<NpcDemoRoot, kAiCtor, 0x1012ea88u>));
BOTW_EXPORT(0x0279fc68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0279fd20, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0279fd5c, &aiPostLeave);
BOTW_EXPORT(0x0279fd68, &NpcDemoRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
