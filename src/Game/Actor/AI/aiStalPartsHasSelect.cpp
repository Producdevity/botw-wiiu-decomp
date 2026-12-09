// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalPartsHasSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool StalPartsHasSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc94u, 0x1048dc98u, 0x1015f0f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015f0e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015f0d8u>>(type);
}

bool StalPartsHasSelect::init_(sead::Heap* heap) { return true; }

void StalPartsHasSelect::leave_() {}

void StalPartsHasSelect::loadParams_() { getStaticParam(&mPartsID_s, "PartsID"); }

bool StalPartsHasSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool StalPartsHasSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x028ff9b8, &StalPartsHasSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028ff6fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028ff750, &StalPartsHasSelect::init_);
BOTW_EXPORT(0x028ff8b8, &StalPartsHasSelect::leave_);
BOTW_EXPORT(0x028ff8bc, &StalPartsHasSelect::loadParams_);

BOTW_EXPORT(0x028ff690, (&constructAiZero<StalPartsHasSelect, kAiCtor, 0x1015f138u>));
BOTW_EXPORT(0x028ffa74, &StalPartsHasSelect::isFinished);
BOTW_EXPORT(0x028ffad8, &StalPartsHasSelect::isFailed);

} // namespace uking::ai
