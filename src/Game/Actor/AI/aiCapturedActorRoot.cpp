#include "Game/Actor/AI/aiCapturedActorRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool CapturedActorRoot::init_(sead::Heap* heap) {
    virtualCall<void>(this, 0x0Cu, 8, heap);
    return true;
}

void CapturedActorRoot::leave_() {}

bool CapturedActorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b5c8u, 0x1048b5ccu, 0x100d8104u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d808cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d807cu>>(type);
}

BOTW_EXPORT(0x02534224, &CapturedActorRoot::init_);
BOTW_EXPORT(0x02534b38, &CapturedActorRoot::leave_);
BOTW_EXPORT(0x02536110, &CapturedActorRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025361d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
