// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniViewWait.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GuardianMiniViewWait::loadParams_() {
    botw::abi::call<void>(0x0295f99cu, this); // base::loadParams_
    getStaticParam(&mASSlotRight_s, "ASSlotRight");
    getStaticParam(&mASSlotLeft_s, "ASSlotLeft");
    getStaticParam(&mASSlotBack_s, "ASSlotBack");
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mArm1NodeName_s, "Arm1NodeName");
    getStaticParam(&mArm2NodeName_s, "Arm2NodeName");
    getStaticParam(&mArm3NodeName_s, "Arm3NodeName");
    getStaticParam(&mIsPartialBind_s, "IsPartialBind");
}

void GuardianMiniViewWait::leave_() {}

bool GuardianMiniViewWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c504u, 0x1048c508u, 0x1010c4d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c4fcu, 0x1048c500u, 0x1010c4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010c4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010c4a0u>>(type);
}

BOTW_EXPORT(0x0269fc90, &GuardianMiniViewWait::loadParams_);

BOTW_EXPORT(0x0269fc30, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0269fc8c, &GuardianMiniViewWait::leave_);
BOTW_EXPORT(0x026a066c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a07a4, &GuardianMiniViewWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
