#include "Game/Actor/AI/aiRemainsLithograph.h"

namespace uking::ai {

bool RemainsLithograph::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d760u, 0x1048d764u, 0x10148bb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148ba4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10148b94u>>(type);
}

BOTW_EXPORT(0x028627e0, (&constructAiZero<RemainsLithograph, kAiCtor, 0x10148c3cu>));
BOTW_EXPORT(0x02862844, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02862c58, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02862c94, &aiPostLeave);
BOTW_EXPORT(0x02862ca0, &RemainsLithograph::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
