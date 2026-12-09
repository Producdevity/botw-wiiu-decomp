#include "Game/Actor/AI/aiNushiWarp.h"

namespace uking::ai {

bool NushiWarp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf14u, 0x1048cf10u, 0x10133a74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10133a64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10133a54u>>(type);
}

BOTW_EXPORT(0x027d6a64, (&constructAiZero<NushiWarp, kAiCtor, 0x10133accu>));
BOTW_EXPORT(0x027d6ac8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027d7178, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027d71b4, &aiPostLeave);
BOTW_EXPORT(0x027d71c0, &NushiWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
