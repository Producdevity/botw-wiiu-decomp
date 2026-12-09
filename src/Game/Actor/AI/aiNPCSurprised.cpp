#include "Game/Actor/AI/aiNPCSurprised.h"

namespace uking::ai {

bool NPCSurprised::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cec0u, 0x1048cec4u, 0x10131efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10131eecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10131edcu>>(type);
}

BOTW_EXPORT(0x027c77e4, (&constructAiZero<NPCSurprised, kAiCtor, 0x10131fa8u>));
BOTW_EXPORT(0x027c787c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027c8720, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027c875c, &aiPostLeave);
BOTW_EXPORT(0x027c8768, &NPCSurprised::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
