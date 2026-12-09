#include "Game/Actor/AI/aiTargetPartsPos.h"

namespace uking::ai {

void TargetPartsPos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetPartsPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPartsPos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetPartsPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df1cu, 0x1048df20u, 0x10167bd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x10167bc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10167bb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10167ba8u>>(type);
}

BOTW_EXPORT(0x02928a4c, &TargetPartsPos::leave_);
BOTW_EXPORT(0x02928eb8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02928ef4, &aiPostLeave);
BOTW_EXPORT(0x02928f00, &TargetPartsPos::isFinished);
BOTW_EXPORT(0x02928f3c, &TargetPartsPos::isFailed);
BOTW_EXPORT(0x02928f78, &TargetPartsPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
