// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOnCliffSurfaceSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool OnCliffSurfaceSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf74u, 0x1048cf78u, 0x10135598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10135588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10135578u>>(type);
}

bool OnCliffSurfaceSelect::init_(sead::Heap* heap) { return true; }

void OnCliffSurfaceSelect::leave_() {}

void OnCliffSurfaceSelect::loadParams_() {
    getMapUnitParam(&mOnCliff_m, "OnCliff");
    getAITreeVariable(&mIsCliffFreeze_a, "IsCliffFreeze");
}

bool OnCliffSurfaceSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool OnCliffSurfaceSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x027e2d54, &OnCliffSurfaceSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027e239c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e23f0, &OnCliffSurfaceSelect::init_);
BOTW_EXPORT(0x027e2b00, &OnCliffSurfaceSelect::leave_);
BOTW_EXPORT(0x027e2b04, &OnCliffSurfaceSelect::loadParams_);

BOTW_EXPORT(0x027e2e10, &OnCliffSurfaceSelect::isFinished);
BOTW_EXPORT(0x027e2e4c, &OnCliffSurfaceSelect::isFailed);

BOTW_EXPORT(0x027e232c, (&constructAiZero<OnCliffSurfaceSelect, kAiCtor, 0x10135630u>));

} // namespace uking::ai
