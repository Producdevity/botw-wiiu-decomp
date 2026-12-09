#include "Game/Actor/AI/aiSeqFirstPointTwo.h"

namespace uking::ai {

bool SeqFirstPointTwo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d928u, 0x1048d92cu, 0x1014f590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014f580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014f570u>>(type);
}

BOTW_EXPORT(0x028902a0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02890a28, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02890a64, &aiPostLeave);
BOTW_EXPORT(0x02890a70, &SeqFirstPointTwo::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
