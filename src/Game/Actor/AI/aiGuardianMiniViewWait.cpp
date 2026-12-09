// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniViewWait.h"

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

BOTW_EXPORT(0x0269fc90, &GuardianMiniViewWait::loadParams_);

} // namespace uking::ai
