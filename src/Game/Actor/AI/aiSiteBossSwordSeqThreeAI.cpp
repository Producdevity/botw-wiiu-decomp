// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSwordSeqThreeAI.h"

namespace uking::ai {

void SiteBossSwordSeqThreeAI::loadParams_() {
    getStaticParam(&mIsSkipLastAction_s, "IsSkipLastAction");
    getDynamicParam(&mIsResetEndTime_d, "IsResetEndTime");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
    getDynamicParam(&mIsNoCharge_d, "IsNoCharge");
    getDynamicParam(&mIsRestart_d, "IsRestart");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mOldTargetPos_d, "OldTargetPos");
}

bool SiteBossSwordSeqThreeAI::init_(sead::Heap* heap) { return true; }

bool SiteBossSwordSeqThreeAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dba0u, 0x1048dba4u, 0x1015b270u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015b260u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015b250u>>(type);
}

bool SiteBossSwordSeqThreeAI::isChangeable() const { return true; }

BOTW_EXPORT(0x028e42f4, &SiteBossSwordSeqThreeAI::loadParams_);

BOTW_EXPORT(0x028e3b78, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028e3bcc, &SiteBossSwordSeqThreeAI::init_);
BOTW_EXPORT(0x028e52f0, &SiteBossSwordSeqThreeAI::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028e53ac, &SiteBossSwordSeqThreeAI::isChangeable);

} // namespace uking::ai
