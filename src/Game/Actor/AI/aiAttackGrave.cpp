#include "Game/Actor/AI/aiAttackGrave.h"

namespace uking::ai {

bool AttackGrave::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b530u, 0x1048b534u, 0x100d1d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d1d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d1d58u>>(type);
}

BOTW_EXPORT(0x02505ab8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02505af4, &aiPostLeave);
BOTW_EXPORT(0x02505b04, &AttackGrave::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
