// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGiantStoneShootAngrySelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GiantStoneShootAngrySelect::loadParams_() {
    getStaticParam(&mThrowableAngryRate_s, "ThrowableAngryRate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mIgniteHandle_d, "IgniteHandle");
}

bool GiantStoneShootAngrySelect::init_(sead::Heap* heap) { return true; }

void GiantStoneShootAngrySelect::leave_() {}

bool GiantStoneShootAngrySelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c230u, 0x1048c234u, 0x101018f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101018e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101018d0u>>(type);
}

bool GiantStoneShootAngrySelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool GiantStoneShootAngrySelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x026589ec, &GiantStoneShootAngrySelect::loadParams_);

BOTW_EXPORT(0x026587f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0265884c, &GiantStoneShootAngrySelect::init_);
BOTW_EXPORT(0x026589e8, &GiantStoneShootAngrySelect::leave_);
BOTW_EXPORT(0x026591e4, &GiantStoneShootAngrySelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026592a0, &GiantStoneShootAngrySelect::isFinished);
BOTW_EXPORT(0x026592dc, &GiantStoneShootAngrySelect::isFailed);

} // namespace uking::ai
