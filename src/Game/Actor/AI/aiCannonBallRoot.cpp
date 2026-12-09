#include "Game/Actor/AI/aiCannonBallRoot.h"

namespace uking::ai {

bool CannonBallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b714u, 0x1048b718u, 0x100d7a18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d7a08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d79f8u>>(type);
}

BOTW_EXPORT(0x02532798, (&constructAiZero<CannonBallRoot, kAiCtor, 0x100d7a48u>));
BOTW_EXPORT(0x025327fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02532a58, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02532a94, &aiPostLeave);
BOTW_EXPORT(0x02532aa0, &CannonBallRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
