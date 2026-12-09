// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyNoticeTerror.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyNoticeTerror::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mNoWarnDist_s, "NoWarnDist");
    getStaticParam(&mNoWarnHeightMin_s, "NoWarnHeightMin");
    getStaticParam(&mNoWarnHeightMax_s, "NoWarnHeightMax");
    getStaticParam(&mNoTerrorDist_s, "NoTerrorDist");
}

bool EnemyNoticeTerror::init_(sead::Heap* heap) { return true; }

void EnemyNoticeTerror::leave_() {}

bool EnemyNoticeTerror::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd84u, 0x1048bd88u, 0x100eef50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eef40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eef30u>>(type);
}

BOTW_EXPORT(0x025d2818, &EnemyNoticeTerror::loadParams_);

BOTW_EXPORT(0x025d18dc, &EnemyNoticeTerror::init_);
BOTW_EXPORT(0x025d2814, &EnemyNoticeTerror::leave_);
BOTW_EXPORT(0x025d342c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025d3474, &EnemyNoticeTerror::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
