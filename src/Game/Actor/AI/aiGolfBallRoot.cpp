// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolfBallRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GolfBallRoot::loadParams_() {
    getStaticParam(&mIntSmashJudgeFrame_s, "IntSmashJudgeFrame");
    getStaticParam(&mIntSmashContinueFrame_s, "IntSmashContinueFrame");
    getStaticParam(&mFloatJudgeSmash_s, "FloatJudgeSmash");
    getStaticParam(&mFloatJudgeStop_s, "FloatJudgeStop");
}

bool GolfBallRoot::init_(sead::Heap* heap) { return true; }

void GolfBallRoot::leave_() {}

bool GolfBallRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2e8u, 0x1048c2e4u, 0x101042d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101042c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101042b0u>>(type);
}

BOTW_EXPORT(0x02669564, &GolfBallRoot::loadParams_);

BOTW_EXPORT(0x026673a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026673fc, &GolfBallRoot::init_);
BOTW_EXPORT(0x02669560, &GolfBallRoot::leave_);
BOTW_EXPORT(0x0266988c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026698d4, &GolfBallRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
