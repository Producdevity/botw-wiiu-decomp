// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalRangeKeepMove.h"

namespace uking::ai {

bool AnimalRangeKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2e0u, 0x1048b2dcu, 0x100ca628u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ca618u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ca608u>>(type);
}

bool AnimalRangeKeepMove::init_(sead::Heap* heap) { return true; }

void AnimalRangeKeepMove::leave_() {}

void AnimalRangeKeepMove::loadParams_() {
    getStaticParam(&mBattleEndTimerMin_s, "BattleEndTimerMin");
    getStaticParam(&mBattleEndTimerMax_s, "BattleEndTimerMax");
    getStaticParam(&mCloseStartDist_s, "CloseStartDist");
    getStaticParam(&mCloseEndDist_s, "CloseEndDist");
    getStaticParam(&mLeaveStartDist_s, "LeaveStartDist");
    getStaticParam(&mLeaveEndDist_s, "LeaveEndDist");
    getStaticParam(&mBattleEndDist_s, "BattleEndDist");
}

BOTW_EXPORT(0x024d8374, &AnimalRangeKeepMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024d731c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024d7370, &AnimalRangeKeepMove::init_);
BOTW_EXPORT(0x024d7eb0, &AnimalRangeKeepMove::leave_);
BOTW_EXPORT(0x024d7eb4, &AnimalRangeKeepMove::loadParams_);

} // namespace uking::ai
