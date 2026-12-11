// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionThrown.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ThrownActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mBody{};
    BOTW_PAD(0xf8, 0x364 - 0xf8);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x437 - 0x368);
    be<u8> mInWaterFlag{};
};
BOTW_CHECK_OFFSET(ThrownActorView, mBody, 0xf4);
BOTW_CHECK_OFFSET(ThrownActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(ThrownActorView, mInWaterFlag, 0x437);

} // namespace

bool Thrown::isFinished() const {
    if (mFlags.isOn(Flag_Finished))
        return true;
    if (botw::abi::call<bool>(0x02425420u, this))
        return true;
    const auto* actor = reinterpret_cast<const ThrownActorView*>(detail::ptrOf(mActor));
    return static_cast<u8>(actor->mInWaterFlag) != 0;
}

void Thrown::leave_() {
    auto* actor = reinterpret_cast<ThrownActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x0378b1f0u, actor, 0u);
    actor->mFlags364 = static_cast<u32>(actor->mFlags364) & ~0x40000000u;
    if (detail::readBool(*mIsOnImpact_s)) {
        botw::abi::call<void>(0x0295163cu, actor);
    }
    if (void* sub = detail::vcallAt<void*>(actor, 0xe8, 0x30c)) {
        botw::abi::call<void>(0x031983c8u, sub, static_cast<u32>(static_cast<u8>(mSavedSubFlag)));
    }
    botw::abi::call<void>(0x02b74ac8u, actor);
    if (botw::abi::call<u32>(0x037966a8u, actor) == 0) {
        if (void* body = detail::ptrOf(actor->mBody)) {
            botw::abi::call<void>(0x0348ce64u, body, static_cast<f32>(mSavedDamping1));
            botw::abi::call<void>(0x0348cf04u, body, static_cast<f32>(mSavedDamping2));
        }
    }
    botw::abi::call<void>(0x0294f828u, actor, mSubState3c);
    if (botw::abi::call<u32>(0x0339695cu, actor) == 0) {
        botw::abi::call<void>(0x0379c1b4u, actor, 44u, 0u);
    }
}

void Thrown::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mIsForceOnly_s, "IsForceOnly");
    getStaticParam(&mIsOnImpact_s, "IsOnImpact");
    getStaticParam(&mAS_s, "AS");
    getStaticParam(&mThrownKey_s, "ThrownKey");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mPower_d, "Power");
    getDynamicParam(&mIsShootByPlayer_d, "IsShootByPlayer");
    getDynamicParam(&mTargetDir_d, "TargetDir");
}

bool Thrown::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048729cu, 0x104872a0u, 0x100b1768u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b1730u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b1720u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b1710u>>(type);
}

BOTW_EXPORT(0x02425598, &Thrown::isFinished);
BOTW_EXPORT(0x02425604, &Thrown::loadParams_);
BOTW_EXPORT(0x02426290, &Thrown::leave_);

BOTW_EXPORT(0x02426ae0, &Thrown::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
