// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetOnMovableNavmeshSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool TargetOnMovableNavmeshSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df14u, 0x1048df18u, 0x101679f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101679e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101679d4u>>(type);
}

bool TargetOnMovableNavmeshSelect::init_(sead::Heap* heap) { return true; }

void TargetOnMovableNavmeshSelect::leave_() {}

void TargetOnMovableNavmeshSelect::loadParams_() {
    getStaticParam(&mCheckDist_s, "CheckDist");
    getStaticParam(&mOnStopCheckDist_s, "OnStopCheckDist");
}

bool TargetOnMovableNavmeshSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetOnMovableNavmeshSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x029286d4, &TargetOnMovableNavmeshSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029280ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02928140, &TargetOnMovableNavmeshSelect::init_);
BOTW_EXPORT(0x0292858c, &TargetOnMovableNavmeshSelect::leave_);
BOTW_EXPORT(0x02928590, &TargetOnMovableNavmeshSelect::loadParams_);

BOTW_EXPORT(0x02928790, &TargetOnMovableNavmeshSelect::isFinished);
BOTW_EXPORT(0x029287cc, &TargetOnMovableNavmeshSelect::isFailed);

BOTW_EXPORT(0x0292807c, (&constructAiZero<TargetOnMovableNavmeshSelect, kAiCtor, 0x10167a98u>));

} // namespace uking::ai
