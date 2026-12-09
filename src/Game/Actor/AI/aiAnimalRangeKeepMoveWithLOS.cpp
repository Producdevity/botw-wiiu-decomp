// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalRangeKeepMoveWithLOS.h"

namespace uking::ai {

bool AnimalRangeKeepMoveWithLOS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2e4u, 0x1048b2e8u, 0x100ca888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ca878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ca868u>>(type);
}

void AnimalRangeKeepMoveWithLOS::leave_() {}

void AnimalRangeKeepMoveWithLOS::loadParams_() {
    getStaticParam(&mFindPathBeginTimer_s, "FindPathBeginTimer");
    getStaticParam(&mNoPathTimer_s, "NoPathTimer");
    getStaticParam(&mCloseStartDist_s, "CloseStartDist");
    getStaticParam(&mCloseEndDist_s, "CloseEndDist");
    getStaticParam(&mLeaveStartDist_s, "LeaveStartDist");
    getStaticParam(&mLeaveEndDist_s, "LeaveEndDist");
    getStaticParam(&mBattleEndDist_s, "BattleEndDist");
    getStaticParam(&mDistFailOnUnreachablePath_s, "DistFailOnUnreachablePath");
}

BOTW_EXPORT(0x024da21c, &AnimalRangeKeepMoveWithLOS::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024d85c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024d9b64, &AnimalRangeKeepMoveWithLOS::leave_);
BOTW_EXPORT(0x024d9b68, &AnimalRangeKeepMoveWithLOS::loadParams_);

} // namespace uking::ai
