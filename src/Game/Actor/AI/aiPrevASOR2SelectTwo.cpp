#include "Game/Actor/AI/aiPrevASOR2SelectTwo.h"

namespace uking::ai {

bool PrevASOR2SelectTwo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d068u, 0x1048d06cu, 0x10137a2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10137a1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10137a0cu>>(type);
}

bool PrevASOR2SelectTwo::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool PrevASOR2SelectTwo::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x027eb56c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027eb86c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027eb8a8, &aiPostLeave);
BOTW_EXPORT(0x027eb8b4, &PrevASOR2SelectTwo::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027eb970, &PrevASOR2SelectTwo::isFinished);
BOTW_EXPORT(0x027eb9d4, &PrevASOR2SelectTwo::isFailed);

} // namespace uking::ai
