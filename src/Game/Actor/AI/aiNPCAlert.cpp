// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCAlert.h"

namespace uking::ai {

void NPCAlert::loadParams_() {
    getStaticParam(&mMinReactionTime_s, "MinReactionTime");
    getStaticParam(&mReleaseDist_s, "ReleaseDist");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsTimeOver_d, "IsTimeOver");
    getDynamicParam(&mIsSitting_d, "IsSitting");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

bool NPCAlert::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdf4u, 0x1048cdf0u, 0x1012cd98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012cd88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012cd78u>>(type);
}

BOTW_EXPORT(0x0278a5ec, &NPCAlert::loadParams_);

BOTW_EXPORT(0x0278934c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0278b8b0, &NPCAlert::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
