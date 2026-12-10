#include "Game/Actor/AI/aiForestGiantRecognizeTarget.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void ForestGiantRecognizeTarget::leave_() { botw::abi::call<void>(0x02950880u, rawPtr(mActor)); }

bool ForestGiantRecognizeTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c034u, 0x1048c038u, 0x100f99c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f99b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f99a4u>>(type);
}

BOTW_EXPORT(0x026236b8, (&constructAiZero<ForestGiantRecognizeTarget, kAiCtor, 0x100f9a30u>));
BOTW_EXPORT(0x0262371c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02623cb8, &ForestGiantRecognizeTarget::leave_);
BOTW_EXPORT(0x02624024, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02624060, &aiPostLeave);
BOTW_EXPORT(0x0262406c, &ForestGiantRecognizeTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
