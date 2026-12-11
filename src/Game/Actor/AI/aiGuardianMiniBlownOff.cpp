// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniBlownOff.h"
#include "botw/globals.h"

namespace uking::ai {

namespace {

struct GuardianMiniNeckRotTask {
    be<u32> mActorSubAddr;
    be<u32> mPriority;
    u8 mFlag8;
    BOTW_PAD(0x9, 0x3);
    be<u32> mVtable;
    be<u32> mVec[3];
    be<f32> mAngle;
    u8 mFlag20;
    BOTW_PAD(0x21, 0x3);
    be<u32> mTail;
};
BOTW_CHECK_SIZE(GuardianMiniNeckRotTask, 0x28);
BOTW_CHECK_OFFSET(GuardianMiniNeckRotTask, mVtable, 0xc);
BOTW_CHECK_OFFSET(GuardianMiniNeckRotTask, mVec, 0x10);
BOTW_CHECK_OFFSET(GuardianMiniNeckRotTask, mAngle, 0x1c);
BOTW_CHECK_OFFSET(GuardianMiniNeckRotTask, mFlag20, 0x20);
BOTW_CHECK_OFFSET(GuardianMiniNeckRotTask, mTail, 0x24);

struct DefaultVec3Raw {
    be<u32> v[3];
};

} // namespace

bool GuardianMiniBlownOff::init_(sead::Heap* heap) {
    auto* task = botw::abi::call<GuardianMiniNeckRotTask*>(0x0308e5a0u, 40u, heap, 4u);
    if (task != nullptr) {
#if BOTW_GUEST_LAYOUT
        task->mActorSubAddr = mActor.raw() + 0x3d4u;
#else
        task->mActorSubAddr = 0u;
#endif
        task->mFlag8 = 0u;
        task->mPriority = 0x08000021u;
        task->mVtable = 0x101095d8u;
        const auto& defVec = botw::global_at<DefaultVec3Raw, 0x10549dd0u>();
        task->mVec[0] = defVec.v[0];
        task->mVec[1] = defVec.v[1];
        task->mVec[2] = defVec.v[2];
        task->mAngle = 0.0f;
        task->mFlag20 = 0u;
        task->mTail = 0u;
    }
    mNeckRotTask = task;
    return task != nullptr;
}

bool GuardianMiniBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c498u, 0x1048c494u, 0x10109590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10109580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10109570u>>(type);
}

void GuardianMiniBlownOff::leave_() {}

void GuardianMiniBlownOff::loadParams_() {
    getStaticParam(&mRotNeckAngle_s, "RotNeckAngle");
    getStaticParam(&mRotNeckSpeed_s, "RotNeckSpeed");
}

BOTW_EXPORT(0x02688380, &GuardianMiniBlownOff::init_);
BOTW_EXPORT(0x026889c8, &GuardianMiniBlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026887c8, &GuardianMiniBlownOff::leave_);
BOTW_EXPORT(0x026887cc, &GuardianMiniBlownOff::loadParams_);

} // namespace uking::ai
