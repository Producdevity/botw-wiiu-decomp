// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWillBallOperated.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct WillBallActorView {
    BOTW_PAD(0x0, 0x364);
    be<u32> flags364;
};
BOTW_CHECK_OFFSET(WillBallActorView, flags364, 0x364);

} // namespace

bool WillBallOperated::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2b8u, 0x1048e2b4u, 0x101727a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10172790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10172780u>>(type);
}

bool WillBallOperated::init_(sead::Heap* heap) { return true; }

void WillBallOperated::loadParams_() {
    getDynamicParam(&mWaitTime_d, "WaitTime");
    getDynamicParam(&mCommand_d, "Command");
    getDynamicParam(&mBasePos_d, "BasePos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mWarpDist_s, "WarpDist");
    getStaticParam(&mAttakedChangeDist_s, "AttakedChangeDist");
    getStaticParam(&mIsAttackedTimeAffect_s, "IsAttackedTimeAffect");
}

bool WillBallOperated::handleMessage_(const ksys::Message& message) {
    if (mFlag5c != 0u)
        return false;
    if (!botw::abi::call<bool>(0x02b38338u, mReceiver40, &message))
        return false;
    auto* actor = reinterpret_cast<WillBallActorView*>(rawPtr(mActor));
    actor->flags364 = static_cast<u32>(actor->flags364) & ~0x01000000u;
    mTimer3c = static_cast<f32>(static_cast<s32>(mIntA0));
    return true;
}

BOTW_EXPORT(0x02979a08, &WillBallOperated::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029771f4, &WillBallOperated::init_);
BOTW_EXPORT(0x02978b64, &WillBallOperated::loadParams_);
BOTW_EXPORT(0x02979060, &WillBallOperated::handleMessage_);

} // namespace uking::ai
