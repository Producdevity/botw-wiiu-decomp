#include "Game/Actor/AI/aiArrowDelete.h"

namespace uking::ai {

bool ArrowDelete::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b3b0u, 0x1048b3b4u, 0x100cc9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cc9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cc9c8u>>(type);
}

BOTW_EXPORT(0x024e5724, (&constructAiZero<ArrowDelete, kAiCtor, 0x100cca1cu>));
BOTW_EXPORT(0x024e5788, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024e5988, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024e59c4, &aiPostLeave);
BOTW_EXPORT(0x024e59d0, &ArrowDelete::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
