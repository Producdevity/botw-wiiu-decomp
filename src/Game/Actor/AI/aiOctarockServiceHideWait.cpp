// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOctarockServiceHideWait.h"

namespace uking::ai {

bool OctarockServiceHideWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf50u, 0x1048cf4cu, 0x10134b9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10134b8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10134b7cu>>(type);
}

bool OctarockServiceHideWait::init_(sead::Heap* heap) { return true; }

void OctarockServiceHideWait::loadParams_() {
    getStaticParam(&mSafeAreaDist_s, "SafeAreaDist");
    getStaticParam(&mSafeAreaDistRange_s, "SafeAreaDistRange");
    getStaticParam(&mMinWaitTime_s, "MinWaitTime");
    getStaticParam(&mMinWaitTimeRand_s, "MinWaitTimeRand");
    getStaticParam(&mNoticeTerrorLevel_s, "NoticeTerrorLevel");
    getStaticParam(&mNoticeWorryRange_s, "NoticeWorryRange");
}

BOTW_EXPORT(0x027deafc, &OctarockServiceHideWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027dd95c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027dd9b0, &OctarockServiceHideWait::init_);
BOTW_EXPORT(0x027de5c8, &OctarockServiceHideWait::loadParams_);

} // namespace uking::ai
