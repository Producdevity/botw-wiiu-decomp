// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKeeseRoam.h"

namespace uking::ai {

bool KeeseRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c788u, 0x1048c784u, 0x101166b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101166a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10116698u>>(type);
}

bool KeeseRoam::init_(sead::Heap* heap) { return true; }

void KeeseRoam::leave_() {}

void KeeseRoam::loadParams_() {
    getStaticParam(&mMinOffsetY_s, "MinOffsetY");
    getStaticParam(&mMaxOffsetY_s, "MaxOffsetY");
    getStaticParam(&mRoamRadius_s, "RoamRadius");
    getStaticParam(&mMinMoveDist_s, "MinMoveDist");
    getStaticParam(&mMaxMoveDist_s, "MaxMoveDist");
    getStaticParam(&mNoWaitRatio_s, "NoWaitRatio");
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

BOTW_EXPORT(0x026e3938, &KeeseRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026e2a40, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026e2a94, &KeeseRoam::init_);
BOTW_EXPORT(0x026e3348, &KeeseRoam::leave_);
BOTW_EXPORT(0x026e334c, &KeeseRoam::loadParams_);

} // namespace uking::ai
