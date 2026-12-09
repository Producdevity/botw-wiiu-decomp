#include "Game/Actor/AI/aiWindGenerator.h"

namespace uking::ai {

bool WindGenerator::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2d0u, 0x1048e2d4u, 0x10172f98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10172f88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10172f78u>>(type);
}

BOTW_EXPORT(0x0297ba94, (&constructAiZero<WindGenerator, kAiCtor, 0x10172fe0u>));
BOTW_EXPORT(0x0297c038, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0297c074, &aiPostLeave);
BOTW_EXPORT(0x0297c080, &WindGenerator::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0297c13c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
