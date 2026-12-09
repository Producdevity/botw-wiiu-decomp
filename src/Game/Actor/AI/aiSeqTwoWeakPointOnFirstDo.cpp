#include "Game/Actor/AI/aiSeqTwoWeakPointOnFirstDo.h"

namespace uking::ai {

bool SeqTwoWeakPointOnFirstDo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d9e0u, 0x1048d9e4u, 0x10151aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x10151a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10151a80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10151a70u>>(type);
}

BOTW_EXPORT(0x028996cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0289982c, &aiPostLeave);
BOTW_EXPORT(0x02899934, &SeqTwoWeakPointOnFirstDo::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
