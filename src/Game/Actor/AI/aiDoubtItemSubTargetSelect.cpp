#include "Game/Actor/AI/aiDoubtItemSubTargetSelect.h"

namespace uking::ai {

bool DoubtItemSubTargetSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba90u, 0x1048ba94u, 0x100e2314u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e2304u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e22f4u>>(type);
}

bool DoubtItemSubTargetSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x0256ccc8, (&constructAiZero<DoubtItemSubTargetSelect, kAiCtor, 0x100e2354u>));
BOTW_EXPORT(0x0256cd2c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0256d07c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0256d0b8, &aiPostLeave);
BOTW_EXPORT(0x0256d0c4, &DoubtItemSubTargetSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0256d180, &DoubtItemSubTargetSelect::isFinished);

} // namespace uking::ai
