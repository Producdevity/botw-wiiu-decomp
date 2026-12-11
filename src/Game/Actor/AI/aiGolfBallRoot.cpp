// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolfBallRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GolfBallRoot::loadParams_() {
    getStaticParam(&mIntSmashJudgeFrame_s, "IntSmashJudgeFrame");
    getStaticParam(&mIntSmashContinueFrame_s, "IntSmashContinueFrame");
    getStaticParam(&mFloatJudgeSmash_s, "FloatJudgeSmash");
    getStaticParam(&mFloatJudgeStop_s, "FloatJudgeStop");
}

bool GolfBallRoot::init_(sead::Heap* heap) { return true; }

void GolfBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    struct ActorHandle {
        u8 mFlag0{};
        u8 mPad1[3]{};
        be<u32> mPtr4{};
        u8 mFlag8{};
        u8 mPad9[3]{};
    };
    BOTW_CHECK_SIZE(ActorHandle, 0xc);
    struct GoalView {
        BOTW_PAD(0x00, 0x38);
        be<f32> mX{};
        be<f32> mY{};
        be<f32> mZ{};
    };
    BOTW_CHECK_OFFSET(GoalView, mX, 0x38);

    const auto& zero_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    mField30 = static_cast<f32>(zero_vec.x);
    mField34 = static_cast<f32>(zero_vec.y);
    mField38 = static_cast<f32>(zero_vec.z);
    mField3c = 0u;
    mFieldA0 = 0u;
    mField48 = 0u;
    mField44 = 0u;
    mField40 = 0u;
    mField3d = 0u;

    auto* actor = rawPtr(mActor);
    if (!actor)
        return;
    botw::GuestLocal<ActorHandle> handle;
    handle->mFlag8 = 0u;
    handle->mFlag0 = 0u;
    handle->mPtr4 = 0u;
    botw::GuestLocal<sead::SafeString> goal_name(
        rodataStr<0x101042e4u>("FldObj_FlagChallengeGoal_A"));
    botw::GuestLocal<sead::SafeString> empty_name(rodataStr<0x101042e0u>(""));
    if (auto* goal = botw::abi::call<const GoalView*>(0x0339a630u, actor, goal_name.ptr(),
                                                      empty_name.ptr(), 0u)) {
        mField54 = static_cast<f32>(static_cast<f64>(static_cast<f32>(goal->mZ)));
        mField50 = static_cast<f32>(static_cast<f64>(static_cast<f32>(goal->mY)));
        mField4c = static_cast<f32>(static_cast<f64>(static_cast<f32>(goal->mX)));
    }
    auto* p = botw::abi::call<void*>(0x033aafe8u, rawPtr(mActor), 0u);
    botw::abi::call<void>(0x033a613cu, mField58, p, 0.0f);
    botw::abi::call<void>(0x033a6174u, mField58, 1u);
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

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
BOTW_EXPORT(0x02667404, &GolfBallRoot::enter_);
BOTW_EXPORT(0x02669560, &GolfBallRoot::leave_);
BOTW_EXPORT(0x0266988c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026698d4, &GolfBallRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
