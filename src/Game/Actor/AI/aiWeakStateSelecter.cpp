// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeakStateSelecter.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WeakStateSelecter::loadParams_() {
    getStaticParam(&mIsAlwaysUpdate_s, "IsAlwaysUpdate");
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
}

bool WeakStateSelecter::init_(sead::Heap* heap) { return true; }

void WeakStateSelecter::leave_() {}

bool WeakStateSelecter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e234u, 0x1048e238u, 0x10170c70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10170c60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10170c50u>>(type);
}

bool WeakStateSelecter::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool WeakStateSelecter::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0296f770, &WeakStateSelecter::loadParams_);

BOTW_EXPORT(0x0296f61c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0296f670, &WeakStateSelecter::init_);
BOTW_EXPORT(0x0296f76c, &WeakStateSelecter::leave_);
BOTW_EXPORT(0x0296f858, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296f8a0, &WeakStateSelecter::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0296f95c, &WeakStateSelecter::isFinished);
BOTW_EXPORT(0x0296f998, &WeakStateSelecter::isFailed);

BOTW_EXPORT(0x0296f5ac, (&constructAiZero<WeakStateSelecter, kAiCtor, 0x10170cf0u>));

} // namespace uking::ai
