#include "Game/Actor/AI/aiBasicStatusRoot.h"

namespace uking::ai {

bool BasicStatusRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490158u, 0x1049294cu, 0x1029c6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029c6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029c69cu>>(type);
}

BOTW_EXPORT(0x032713d8, (&constructAiZero<BasicStatusRoot, kAiCtor, 0x1029c72cu>));
BOTW_EXPORT(0x032716cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x03271708, &aiPostLeave);
BOTW_EXPORT(0x03271714, &BasicStatusRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032717d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
